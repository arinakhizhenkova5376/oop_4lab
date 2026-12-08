#pragma once
#include <string>

class Order;

class Discount {
public:
    virtual ~Discount() = default;
    virtual void apply(Order& order) const = 0;
    virtual std::string getName() const = 0;
};

class PercentDiscount : public Discount {
public:
    void apply(Order& order) const override;
    std::string getName() const override { return "percent10"; }
};

class CashbackDiscount : public Discount {
public:
    void apply(Order& order) const override;
    std::string getName() const override { return "cashback5"; }
};

class FreeDeliveryDiscount : public Discount {
public:
    void apply(Order& order) const override;
    std::string getName() const override { return "freedelivery"; }
};

class GiftDiscount : public Discount {
public:
    void apply(Order& order) const override;
    std::string getName() const override { return "gift"; }
};