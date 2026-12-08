#pragma once
#include <string>
#include <vector>
#include <memory>
#include "Commands.h"
#include "OrderMediator.h"
#include "Attributes.h"
#include "LoggingProxy.h"

class Warehouse;
class OrderManager;
class ProductFactory;

class StoreFacade {
private:
    std::shared_ptr<Warehouse> mainWarehouse_;
    std::shared_ptr<Warehouse> secondaryWarehouse_;
    std::shared_ptr<OrderManager> orderManager_;
    std::shared_ptr<IOrderMediator> mediator_;
    std::shared_ptr<LoggingProxy> logger_;

public:
    StoreFacade(std::shared_ptr<Warehouse> mainWh,
                std::shared_ptr<Warehouse> secondaryWh,
                std::shared_ptr<OrderManager> orderMgr,
                std::shared_ptr<IOrderMediator> mediator,
                std::shared_ptr<LoggingProxy> logger = nullptr);

    void logUserAction(const std::string& input);
    void reportError(const std::string& err);

    CommandResult setLogger(const std::string& type, const std::string& filename = "");
    CommandResult setFormat(const std::string& type);

    CommandResult addProduct(const std::string& factoryType, int id, const std::string& name, Price price, Quantity quantity, Weight weight);
    CommandResult updateProductPrice(int productId, Price newPrice);
    CommandResult updateProductQuantity(int productId, int delta);
    CommandResult transferProduct(int productId, const std::string& targetWarehouseName);
    CommandResult removeProduct(int productId);

    CommandResult createOrder(const std::string& customer, const std::string& region, const std::vector<OrderItemRequest>& items, const std::string& deliveryType, const std::vector<std::string>& discountTypes);
    CommandResult confirmPayment(int orderId);
    CommandResult shipOrder(int orderId);
    CommandResult deliverOrder(int orderId);
    CommandResult cancelOrder(int orderId);

    CommandResult listProducts(const std::string& warehouseName = "main") const;
    CommandResult listOrders() const;
    CommandResult showStatistics() const;
};