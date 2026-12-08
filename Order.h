#pragma once
#include <string>
#include <vector>
#include <memory>
#include <iostream>
#include "OrderItem.h"
#include "Deliveries.h"
#include "Discounts.h"
#include "Observer.h"

class Order : public IObservable {
private:
    int id_;
    std::string customer_;
    std::vector<std::shared_ptr<OrderItem>> items_;
    OrderStatus status_;
    std::shared_ptr<Delivery> delivery_;
    Price discountAmount_;
    Price bonusBalance_;
    Price deliveryCost_;
    Price paidAmount_; 
    std::string region_;
    std::vector<std::weak_ptr<IObserver>> observers_;

public:
    Order(int id, const std::string& customer, const std::string& region = "Россия");

    void subscribe(std::shared_ptr<IObserver> observer) override;
    void unsubscribe(std::shared_ptr<IObserver> observer) override;
    void notify(const OrderEvent& event) override;

    friend Order& operator+(Order& order, const Discount& discount);
    friend Order& operator<<(std::shared_ptr<Delivery> delivery, Order& order);
    friend bool operator==(const Order& lhs, const Order& rhs);
    friend std::ostream& operator<<(std::ostream& os, const Order& order);

    void addItem(std::shared_ptr<OrderItem> item);
    void removeItem(int productId);
    Weight getTotalWeight() const;
    Price getItemsSubtotal() const;
    Price getTotalPrice() const;
    Price getPaidAmount() const { return paidAmount_; }

    void setStatus(OrderStatus newStatus);
    void applyDiscount(const Discount& discount);
    void setDelivery(std::shared_ptr<Delivery> delivery);
    std::shared_ptr<Delivery> getDelivery() const { return delivery_; }

    void addDiscountAmount(Price amount);
    void addBonus(Price amount);
    void setDeliveryCost(Price cost);
    Price getBonusBalance() const { return bonusBalance_; }

    int getId() const { return id_; }
    const std::string& getRegion() const { return region_; }
    const std::string& getCustomer() const { return customer_; }
    OrderStatus getStatus() const { return status_; }
    const std::vector<std::shared_ptr<OrderItem>>& getItems() const { return items_; }

    std::string toString() const;
};