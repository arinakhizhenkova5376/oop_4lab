#pragma once
#include <memory>
#include <unordered_map>
#include <string>
#include <vector>
#include <utility>
#include "Commands.h"
#include "Warehouse.h"
#include "OrderManager.h"
#include "DeliveryProxy.h"
#include "Discounts.h"

class IOrderMediator {
public:
    virtual ~IOrderMediator() = default;

    virtual CommandResult createOrder(
        const std::string& customer,
        const std::string& region,
        const std::vector<OrderItemRequest>& items,
        const std::string& deliveryType,
        const std::vector<std::string>& discountTypes
    ) = 0;

    virtual CommandResult confirmPayment(int orderId) = 0;
    virtual CommandResult shipOrder(int orderId) = 0;
    virtual CommandResult deliverOrder(int orderId) = 0;
    virtual CommandResult cancelOrder(int orderId) = 0;

    virtual bool hasActiveOrdersForProduct(int productId) const = 0;
};

class OrderMediator : public IOrderMediator {
private:
    std::shared_ptr<Warehouse> warehouse_;
    std::shared_ptr<OrderManager> orderManager_;
    std::unordered_map<std::string, std::shared_ptr<DeliveryProxy>> deliveries_;
    std::unordered_map<std::string, std::shared_ptr<Discount>> discounts_;

    void rollbackReservations(const std::vector<std::pair<int, int>>& reservedPairs);

public:
    OrderMediator(std::shared_ptr<Warehouse> warehouse, std::shared_ptr<OrderManager> orderManager);

    CommandResult createOrder(
        const std::string& customer,
        const std::string& region,
        const std::vector<OrderItemRequest>& items,
        const std::string& deliveryType,
        const std::vector<std::string>& discountTypes
    ) override;

    CommandResult confirmPayment(int orderId) override;
    CommandResult shipOrder(int orderId) override;
    CommandResult deliverOrder(int orderId) override;
    CommandResult cancelOrder(int orderId) override;

    bool hasActiveOrdersForProduct(int productId) const override;
};