#pragma once
#include <chrono>
#include <memory>

enum class OrderStatus {
    Pending,
    Paid,
    Shipped,
    Delivered,
    Cancelled
};

struct OrderEvent {
    int orderId;
    OrderStatus oldStatus;
    OrderStatus newStatus;
    std::chrono::system_clock::time_point timestamp;
};

class IObserver {
public:
    virtual ~IObserver() = default;
    virtual void onOrderEvent(const OrderEvent& event) = 0;
};

class IObservable {
public:
    virtual ~IObservable() = default;
    virtual void subscribe(std::shared_ptr<IObserver> observer) = 0;
    virtual void unsubscribe(std::shared_ptr<IObserver> observer) = 0;
    virtual void notify(const OrderEvent& event) = 0;
};