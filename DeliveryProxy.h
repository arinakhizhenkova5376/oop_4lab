#pragma once
#include <memory>
#include <string>
#include <unordered_map>
#include "Deliveries.h"

class DeliveryProxy : public Delivery {
private:
    std::shared_ptr<Delivery> realDelivery_;
    mutable std::unordered_map<int, Price> costCache_;

public:
    explicit DeliveryProxy(std::shared_ptr<Delivery> realDelivery);

    Price getCost(const Order& order) const override;
    std::string getEstimatedTime() const override;
    bool isAvailable(const Order& order) const override;
    std::string getName() const override;

    void invalidateCache(int orderId) const { costCache_.erase(orderId); }
};
