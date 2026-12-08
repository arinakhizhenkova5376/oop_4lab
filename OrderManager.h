#pragma once
#include <vector>
#include <unordered_set>
#include <string>
#include <memory>
#include "Order.h"
#include "Observer.h"
#include "LoggingProxy.h"

class OrderManager : public IObserver, public std::enable_shared_from_this<OrderManager> {
private:
    std::vector<std::shared_ptr<Order>> orders_;
    std::unordered_set<std::string> customers_;
    Price turnover_;
    size_t maxActiveOrders_;
    size_t activeOrdersCount_;
    int nextOrderId_ = 1;
    std::shared_ptr<LoggingProxy> logger_;

public:
    explicit OrderManager(size_t maxActiveOrders);

    void setLogger(std::shared_ptr<LoggingProxy> logger) { logger_ = logger; }

    int allocateNextOrderId() { return nextOrderId_++; }

    std::shared_ptr<Order> createOrder(int id, const std::string& customer, const std::vector<std::shared_ptr<OrderItem>>& items, const std::string& region = "Россия");
    std::shared_ptr<Order> findOrderById(int orderId) const;
    const std::vector<std::shared_ptr<Order>>& getAllOrders() const { return orders_; }

    void updateStatus(int orderId, OrderStatus newStatus);
    void onOrderEvent(const OrderEvent& event) override;

    Price getTurnover() const { return turnover_; }
    size_t getCustomerCount() const { return customers_.size(); }
    size_t getActiveOrdersCount() const { return activeOrdersCount_; }
    size_t getMaxActiveOrders() const { return maxActiveOrders_; }
};