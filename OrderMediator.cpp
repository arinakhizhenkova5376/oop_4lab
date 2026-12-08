#include "OrderMediator.h"
#include "OrderItem.h"
#include <stdexcept>
#include <algorithm>

OrderMediator::OrderMediator(std::shared_ptr<Warehouse> warehouse,  std::shared_ptr<OrderManager> orderManager) : warehouse_(std::move(warehouse)), orderManager_(std::move(orderManager)) {
    deliveries_["courier"] = std::make_shared<DeliveryProxy>(std::make_shared<CourierDelivery>());
    deliveries_["pickup"]  = std::make_shared<DeliveryProxy>(std::make_shared<PickupDelivery>());
    deliveries_["post"]    = std::make_shared<DeliveryProxy>(std::make_shared<PostDelivery>());

    discounts_["percent10"]    = std::make_shared<PercentDiscount>();
    discounts_["cashback5"]    = std::make_shared<CashbackDiscount>();
    discounts_["freedelivery"] = std::make_shared<FreeDeliveryDiscount>();
    discounts_["gift"]         = std::make_shared<GiftDiscount>();
}

void OrderMediator::rollbackReservations(const std::vector<std::pair<int, int>>& reservedPairs) {
    for (const auto& pair : reservedPairs) {
        try {
            warehouse_->releaseReserve(pair.first, pair.second);
        } catch (...) {
        }
    }
}

CommandResult OrderMediator::createOrder(
    const std::string& customer,
    const std::string& region,
    const std::vector<OrderItemRequest>& items,
    const std::string& deliveryType,
    const std::vector<std::string>& discountTypes) {

    if (items.empty()) {
        return CommandResult::fail("заказ должен содержать хотя бы одну позицию");
    }

    auto delIt = deliveries_.find(deliveryType);
    if (delIt == deliveries_.end()) {
        return CommandResult::fail("неизвестный способ доставки '" + deliveryType + "' (доступны: courier, pickup, post)");
    }

    for (const auto& dName : discountTypes) {
        if (discounts_.find(dName) == discounts_.end()) {
            return CommandResult::fail("неизвестная акция '" + dName + "' (доступны: percent10, cashback5, freedelivery, gift)");
        }
    }

    std::vector<std::pair<int, int>> reservedSoFar;
    std::vector<std::shared_ptr<OrderItem>> orderItems;

    try {
        for (const auto& req : items) {
            if (req.quantity <= 0) {
                throw std::invalid_argument("количество товара ID " + std::to_string(req.productId) + " должно быть > 0");
            }
            const Product* prod = warehouse_->findById(req.productId);
            if (!prod) {
                throw std::runtime_error("товар с ID " + std::to_string(req.productId) + " не найден на складе");
            }

            warehouse_->reserveStock(req.productId, req.quantity);
            reservedSoFar.emplace_back(req.productId, req.quantity);

            auto pType = ProductType::getType(prod->getCategory(), prod->getWeight().getValue(), prod->getPrice().getKopecks() / 100.0);
            orderItems.push_back(std::make_shared<OrderItem>(
                prod->getId(),
                prod->getName(),
                req.quantity,
                prod->getPrice(),
                prod->getWeight(),
                pType
            ));
        }

        int orderId = orderManager_->allocateNextOrderId();
        auto order = orderManager_->createOrder(orderId, customer, orderItems, region);

        for (const auto& dName : discountTypes) {
            *order + *discounts_[dName];
        }

        auto proxy = delIt->second;
        proxy->invalidateCache(order->getId());
        if (!proxy->isAvailable(*order)) {
            throw std::runtime_error("выбранная доставка '" + deliveryType + "' недоступна для данного веса/региона");
        }
        proxy << *order;

        if (std::find(discountTypes.begin(), discountTypes.end(), "freedelivery") != discountTypes.end()) {
            *order + *discounts_["freedelivery"];
        }

        return CommandResult::ok("Создан " + order->toString());

    } catch (const std::exception& e) {
        rollbackReservations(reservedSoFar);
        return CommandResult::fail(e.what());
    }
}

CommandResult OrderMediator::confirmPayment(int orderId) {
    auto order = orderManager_->findOrderById(orderId);
    if (!order) {
        return CommandResult::fail("заказ #" + std::to_string(orderId) + " не найден");
    }
    if (order->getStatus() == OrderStatus::Paid) {
        return CommandResult::fail("заказ #" + std::to_string(orderId) + " уже оплачен (повторная оплата отклонена)");
    }
    if (order->getStatus() != OrderStatus::Pending) {
        return CommandResult::fail("оплатить можно только заказ в статусе 'ожидает оплаты'");
    }

    orderManager_->updateStatus(orderId, OrderStatus::Paid);
    return CommandResult::ok("Оплата заказа #" + std::to_string(orderId) + " подтверждена. Зафиксирована сумма: " + order->getPaidAmount().toString());
}

CommandResult OrderMediator::shipOrder(int orderId) {
    auto order = orderManager_->findOrderById(orderId);
    if (!order) {
        return CommandResult::fail("заказ #" + std::to_string(orderId) + " не найден");
    }
    if (order->getStatus() != OrderStatus::Paid) {
        return CommandResult::fail("отправить можно только оплаченный заказ (текущий статус не Paid)");
    }

    auto delivery = order->getDelivery();
    if (!delivery) {
        return CommandResult::fail("для заказа #" + std::to_string(orderId) + " не задана доставка");
    }

    auto proxy = std::dynamic_pointer_cast<DeliveryProxy>(delivery);
    if (proxy) {
        proxy->invalidateCache(orderId);
    }
    if (!delivery->isAvailable(*order)) {
        return CommandResult::fail("доставка '" + delivery->getName() + "' стала недоступна для заказа #" + std::to_string(orderId) + "; отправка отменена, резерв сохранён");
    }

    for (const auto& item : order->getItems()) {
        if (item && item->getProductId() > 0) { 
            warehouse_->commitReserve(item->getProductId(), item->getQuantity());
        }
    }

    orderManager_->updateStatus(orderId, OrderStatus::Shipped);
    return CommandResult::ok("Заказ #" + std::to_string(orderId) + " передан в доставку (" + delivery->getName() + ").");
}

CommandResult OrderMediator::deliverOrder(int orderId) {
    auto order = orderManager_->findOrderById(orderId);
    if (!order) {
        return CommandResult::fail("заказ #" + std::to_string(orderId) + " не найден");
    }
    if (order->getStatus() != OrderStatus::Shipped) {
        return CommandResult::fail("подтвердить доставку можно только для отправленного заказа");
    }

    orderManager_->updateStatus(orderId, OrderStatus::Delivered);
    return CommandResult::ok("Доставка заказа #" + std::to_string(orderId) + " подтверждена.");
}

CommandResult OrderMediator::cancelOrder(int orderId) {
    auto order = orderManager_->findOrderById(orderId);
    if (!order) {
        return CommandResult::fail("заказ #" + std::to_string(orderId) + " не найден");
    }
    if (order->getStatus() == OrderStatus::Cancelled) {
        return CommandResult::fail("заказ #" + std::to_string(orderId) + " уже отменён");
    }
    if (order->getStatus() == OrderStatus::Shipped || order->getStatus() == OrderStatus::Delivered) {
        return CommandResult::fail("нельзя отменить заказ #" + std::to_string(orderId) + " после его отправки");
    }

    for (const auto& item : order->getItems()) {
        if (item && item->getProductId() > 0) {
            warehouse_->releaseReserve(item->getProductId(), item->getQuantity());
        }
    }

    orderManager_->updateStatus(orderId, OrderStatus::Cancelled);
    return CommandResult::ok("Заказ #" + std::to_string(orderId) + " отменён, резерв товаров возвращён на склад.");
}

bool OrderMediator::hasActiveOrdersForProduct(int productId) const {
    for (const auto& order : orderManager_->getAllOrders()) {
        if (!order) continue;
        OrderStatus st = order->getStatus();
        if (st == OrderStatus::Pending || st == OrderStatus::Paid || st == OrderStatus::Shipped) {
            for (const auto& item : order->getItems()) {
                if (item && item->getProductId() == productId) return true;
            }
        }
    }
    return false;
}