#include "StoreFacade.h"
#include "Warehouse.h"
#include "OrderManager.h"
#include "ProductFactory.h"
#include <sstream>

StoreFacade::StoreFacade(std::shared_ptr<Warehouse> mainWh,
                         std::shared_ptr<Warehouse> secondaryWh,
                         std::shared_ptr<OrderManager> orderMgr,
                         std::shared_ptr<IOrderMediator> mediator,
                         std::shared_ptr<LoggingProxy> logger)
    : mainWarehouse_(mainWh), secondaryWarehouse_(secondaryWh), orderManager_(orderMgr), mediator_(mediator) {
    if (logger) {
        logger_ = logger;
    } else {
        logger_ = std::make_shared<LoggingProxy>();
    }
    if (mainWarehouse_) mainWarehouse_->setLogger(logger_);
    if (secondaryWarehouse_) secondaryWarehouse_->setLogger(logger_);
    if (orderManager_) orderManager_->setLogger(logger_);
}

void StoreFacade::logUserAction(const std::string& input) {
    if (logger_ && !input.empty()) {
        logger_->log("INFO", "USER", "Команда: " + input);
    }
}

void StoreFacade::reportError(const std::string& err) {
    if (logger_) {
        logger_->log("ERROR", "ERROR", err);
    }
}

CommandResult StoreFacade::setLogger(const std::string& type, const std::string& filename) {
    try {
        logger_->setLoggerFromString(type, filename);
        return CommandResult::ok("Логгер переключен на: " + type);
    } catch (const std::exception& e) {
        reportError(e.what());
        return CommandResult::fail(e.what());
    }
}

CommandResult StoreFacade::setFormat(const std::string& type) {
    try {
        logger_->setFormatterFromString(type);
        return CommandResult::ok("Формат логов переключен на: " + type);
    } catch (const std::exception& e) {
        reportError(e.what());
        return CommandResult::fail(e.what());
    }
}

CommandResult StoreFacade::addProduct(const std::string& factoryType, int id, const std::string& name, Price price, Quantity quantity, Weight weight) {
    try {
        std::unique_ptr<ProductFactory> factory;
        if (factoryType == "smartphone") factory = std::make_unique<SmartphoneFactory>();
        else if (factoryType == "laptop") factory = std::make_unique<LaptopFactory>();
        else if (factoryType == "tshirt") factory = std::make_unique<TShirtFactory>();
        else if (factoryType == "jacket") factory = std::make_unique<JacketFactory>();
        else if (factoryType == "milk") factory = std::make_unique<MilkFactory>();
        else if (factoryType == "bread") factory = std::make_unique<BreadFactory>();
        else {
            std::string err = "неизвестный тип товара '" + factoryType + "' (доступны: smartphone, laptop, tshirt, jacket, milk, bread)";
            reportError(err);
            return CommandResult::fail(err);
        }

        auto product = factory->createProduct(id, name, price, quantity, weight);
        mainWarehouse_->addProduct(std::move(product));
        return CommandResult::ok("Товар [ID: " + std::to_string(id) + "] '" + name + "' добавлен на основной склад.");
    } catch (const std::exception& e) {
        reportError(e.what());
        return CommandResult::fail(e.what());
    }
}

CommandResult StoreFacade::updateProductPrice(int productId, Price newPrice) {
    try {
        mainWarehouse_->updateProductPrice(productId, newPrice);
        return CommandResult::ok("Цена товара ID " + std::to_string(productId) + " обновлена до " + newPrice.toString() + ".");
    } catch (const std::exception& e) {
        reportError(e.what());
        return CommandResult::fail(e.what());
    }
}

CommandResult StoreFacade::updateProductQuantity(int productId, int delta) {
    try {
        mainWarehouse_->updateProductQuantity(productId, delta);
        int phys = mainWarehouse_->findById(productId)->getQuantity().getValue();
        int avail = mainWarehouse_->getAvailableQuantity(productId);
        return CommandResult::ok("Остаток товара ID " + std::to_string(productId) + " изменён. Физически: " + std::to_string(phys) + " шт., доступно к заказу: " + std::to_string(avail) + " шт.");
    } catch (const std::exception& e) {
        reportError(e.what());
        return CommandResult::fail(e.what());
    }
}

CommandResult StoreFacade::transferProduct(int productId, const std::string& targetWarehouseName) {
    try {
        if (targetWarehouseName != "secondary" && targetWarehouseName != "main") {
            std::string err = "неизвестный целевой склад '" + targetWarehouseName + "' (доступны: main, secondary)";
            reportError(err);
            return CommandResult::fail(err);
        }

        Warehouse* src = (targetWarehouseName == "secondary") ? mainWarehouse_.get() : secondaryWarehouse_.get();
        Warehouse* dst = (targetWarehouseName == "secondary") ? secondaryWarehouse_.get() : mainWarehouse_.get();

        if (src == mainWarehouse_.get()) {
            if (mainWarehouse_->getReservedQuantity(productId) > 0 || mediator_->hasActiveOrdersForProduct(productId)) {
                std::string err = "невозможно переместить товар ID " + std::to_string(productId) + ": он участвует в активных заказах или имеет резерв";
                reportError(err);
                return CommandResult::fail(err);
            }
        }

        const Product* prod = src->findById(productId);
        if (!prod) {
            std::string err = "товар с ID " + std::to_string(productId) + " не найден на исходном складе";
            reportError(err);
            return CommandResult::fail(err);
        }

        const_cast<Product*>(prod)->transferTo(*dst);
        src->removeById(productId);

        if (logger_) {
            logger_->log("INFO", "WAREHOUSE", "Товар ID " + std::to_string(productId) + " перемещён на склад " + targetWarehouseName);
        }
        return CommandResult::ok("Товар ID " + std::to_string(productId) + " перемещён на склад '" + targetWarehouseName + "'.");
    } catch (const std::exception& e) {
        reportError(e.what());
        return CommandResult::fail(e.what());
    }
}

CommandResult StoreFacade::removeProduct(int productId) {
    try {
        if (mainWarehouse_->getReservedQuantity(productId) > 0 || mediator_->hasActiveOrdersForProduct(productId)) {
            std::string err = "невозможно удалить товар ID " + std::to_string(productId) + ": он зарезервирован или входит в активный заказ";
            reportError(err);
            return CommandResult::fail(err);
        }
        if (!mainWarehouse_->removeById(productId)) {
            std::string err = "товар с ID " + std::to_string(productId) + " не найден на основном складе";
            reportError(err);
            return CommandResult::fail(err);
        }
        return CommandResult::ok("Товар ID " + std::to_string(productId) + " удалён со склада.");
    } catch (const std::exception& e) {
        reportError(e.what());
        return CommandResult::fail(e.what());
    }
}

CommandResult StoreFacade::createOrder(const std::string& customer, const std::string& region, const std::vector<OrderItemRequest>& items, const std::string& deliveryType, const std::vector<std::string>& discountTypes) {
    auto res = mediator_->createOrder(customer, region, items, deliveryType, discountTypes);
    if (!res.success) reportError(res.message);
    return res;
}

CommandResult StoreFacade::confirmPayment(int orderId) {
    auto res = mediator_->confirmPayment(orderId);
    if (!res.success) reportError(res.message);
    return res;
}

CommandResult StoreFacade::shipOrder(int orderId) {
    auto res = mediator_->shipOrder(orderId);
    if (!res.success) reportError(res.message);
    return res;
}

CommandResult StoreFacade::deliverOrder(int orderId) {
    auto res = mediator_->deliverOrder(orderId);
    if (!res.success) reportError(res.message);
    return res;
}

CommandResult StoreFacade::cancelOrder(int orderId) {
    auto res = mediator_->cancelOrder(orderId);
    if (!res.success) reportError(res.message);
    return res;
}

CommandResult StoreFacade::listProducts(const std::string& warehouseName) const {
    const Warehouse* wh = nullptr;
    if (warehouseName == "main") wh = mainWarehouse_.get();
    else if (warehouseName == "secondary") wh = secondaryWarehouse_.get();
    else {
        return CommandResult::fail("неизвестный склад '" + warehouseName + "' (используйте main или secondary)");
    }

    std::ostringstream oss;
    oss << "Склад [" << warehouseName << "] (" << wh->getCurrentSize() << "/" << wh->getMaxSize() << ")\n";
    if (wh->getCurrentSize() == 0) {
        oss << "  [склад пуст]";
        return CommandResult::ok(oss.str());
    }

    for (auto it = wh->begin(); it != wh->end(); ++it) {
        int id = it->getId();
        int phys = it->getQuantity().getValue();
        int res = wh->getReservedQuantity(id);
        int avail = phys - res;
        oss << "  [ID: " << id << "] " << it->getName() << " | кат: " << it->getCategory() << " | цена: " << it->getPrice().toString() << " | остаток: " << phys << " (резерв: " << res << ", доступно: " << avail << ")" << " | вес: " << it->getWeight().getValue() << " кг\n";
    }
    return CommandResult::ok(oss.str());
}

CommandResult StoreFacade::listOrders() const {
    const auto& orders = orderManager_->getAllOrders();
    std::ostringstream oss;
    oss << "Список заказов (всего: " << orders.size() << ")\n";
    if (orders.empty()) {
        oss << "  [заказов пока нет]";
        return CommandResult::ok(oss.str());
    }
    for (const auto& order : orders) {
        if (order) {
            oss << "  " << order->toString() << "\n";
        }
    }
    return CommandResult::ok(oss.str());
}

CommandResult StoreFacade::showStatistics() const {
    std::ostringstream oss;
    oss << "Сводная статистика магазина\n"
        << "  Позиций на основном складе: " << mainWarehouse_->getCurrentSize() << " / " << mainWarehouse_->getMaxSize() << "\n"
        << "  Позиций на резервном складе: " << secondaryWarehouse_->getCurrentSize() << " / " << secondaryWarehouse_->getMaxSize() << "\n"
        << "  Активных заказов: " << orderManager_->getActiveOrdersCount() << " / " << orderManager_->getMaxActiveOrders() << "\n"
        << "  Уникальных клиентов: " << orderManager_->getCustomerCount() << "\n"
        << "  Подтверждённый оборот: " << orderManager_->getTurnover().toString();
    return CommandResult::ok(oss.str());
}