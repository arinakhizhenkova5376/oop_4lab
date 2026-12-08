#include "OrderManager.h"
#include <stdexcept>

OrderManager::OrderManager(size_t maxActiveOrders)
    : turnover_(0), maxActiveOrders_(maxActiveOrders), activeOrdersCount_(0) {}

std::shared_ptr<Order> OrderManager::createOrder(int id, const std::string& customer, const std::vector<std::shared_ptr<OrderItem>>& items, const std::string& region) {
    if (activeOrdersCount_ >= maxActiveOrders_) {
        throw std::runtime_error("превышен лимит активных заказов (" + std::to_string(maxActiveOrders_) + ")");
    }

    auto order = std::make_shared<Order>(id, customer, region);
    for (size_t i = 0; i < items.size(); ++i) {
        order->addItem(items[i]);
    }

    order->subscribe(shared_from_this());
    orders_.push_back(order);
    customers_.insert(customer);
    ++activeOrdersCount_;

    if (logger_) {
        logger_->log("INFO", "ORDER", "Создан заказ #" + std::to_string(id) + " для клиента " + customer);
    }

    return order;
}

std::shared_ptr<Order> OrderManager::findOrderById(int orderId) const {
    for (size_t i = 0; i < orders_.size(); ++i) {
        if (orders_[i] && orders_[i]->getId() == orderId) return orders_[i];
    }
    return nullptr;
}

void OrderManager::updateStatus(int orderId, OrderStatus newStatus) {
    auto order = findOrderById(orderId);
    if (!order) {
        throw std::runtime_error("заказ #" + std::to_string(orderId) + " не найден");
    }
    order->setStatus(newStatus);
}

void OrderManager::onOrderEvent(const OrderEvent& event) {
    auto order = findOrderById(event.orderId);
    if (!order) return;

    if (event.oldStatus != OrderStatus::Paid && event.newStatus == OrderStatus::Paid) {
        turnover_ = turnover_ + order->getPaidAmount();
    }

    if (event.oldStatus == OrderStatus::Paid && event.newStatus == OrderStatus::Cancelled) {
        turnover_ = turnover_ - order->getPaidAmount();
    }

    if ((event.newStatus == OrderStatus::Cancelled || event.newStatus == OrderStatus::Delivered) &&
        event.oldStatus != OrderStatus::Cancelled &&
        event.oldStatus != OrderStatus::Delivered) {
        if (activeOrdersCount_ > 0) --activeOrdersCount_;
    }

    std::string msg = "Заказ #" + std::to_string(event.orderId) + " сменил статус | Оборот: " + turnover_.toString() + " | Активных заказов: " + std::to_string(activeOrdersCount_) + "/" + std::to_string(maxActiveOrders_);
    if (logger_) {
        logger_->log("INFO", "ORDER", msg);
    } else {
        LoggingProxy::log("ORDER", msg);
    }
}