#pragma once
#include <string>
#include "Attributes.h"

class Order;

class Delivery {
public:
    virtual ~Delivery() = default;
    virtual Price getCost(const Order& order) const = 0;
    virtual std::string getEstimatedTime() const = 0;
    virtual bool isAvailable(const Order& order) const = 0;
    virtual std::string getName() const = 0;
};

class CourierDelivery : public Delivery {
public:
    Price getCost(const Order&) const override { return Price::fromRubles(500.0); }
    std::string getEstimatedTime() const override { return "1-2 дня"; }
    bool isAvailable(const Order& order) const override;
    std::string getName() const override { return "courier"; }
};

class PickupDelivery : public Delivery {
public:
    Price getCost(const Order&) const override { return Price(0); }
    std::string getEstimatedTime() const override { return "1-3 дня"; }
    bool isAvailable(const Order&) const override { return true; }
    std::string getName() const override { return "pickup"; }
};

class PostDelivery : public Delivery {
public:
    Price getCost(const Order&) const override { return Price::fromRubles(200.0); }
    std::string getEstimatedTime() const override { return "5-10 дней"; }
    bool isAvailable(const Order& order) const override;
    std::string getName() const override { return "post"; }
};