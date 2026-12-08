#include "DeliveryProxy.h"
#include "Order.h"
#include <stdexcept>

DeliveryProxy::DeliveryProxy(std::shared_ptr<Delivery> realDelivery) : realDelivery_(std::move(realDelivery)) {}

Price DeliveryProxy::getCost(const Order& order) const {
    if (!realDelivery_) throw std::runtime_error("реальный способ доставки не задан");

    auto it = costCache_.find(order.getId());
    if (it != costCache_.end()) {
        return it->second;
    }

    if (!isAvailable(order)) {
        throw std::runtime_error("доставка '" + getName() + "' недоступна для веса или региона заказа #" + std::to_string(order.getId()));
    }

    Price cost = realDelivery_->getCost(order);
    costCache_[order.getId()] = cost;
    return cost;
}

std::string DeliveryProxy::getEstimatedTime() const {
    return realDelivery_ ? realDelivery_->getEstimatedTime() : "неизвестно";
}

std::string DeliveryProxy::getName() const {
    return realDelivery_ ? realDelivery_->getName() : "unknown";
}

bool DeliveryProxy::isAvailable(const Order& order) const {
    if (!realDelivery_) return false;
    double w = order.getTotalWeight().getValue();
    if (w <= 0.0 || w > 50.0) return false;
    if (order.getRegion().empty() || order.getRegion() == "недоступный регион") return false;
    return realDelivery_->isAvailable(order);
}