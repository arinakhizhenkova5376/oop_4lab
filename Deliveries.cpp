#include "Deliveries.h"
#include "Order.h"

bool CourierDelivery::isAvailable(const Order& order) const {
    return order.getTotalWeight().getValue() <= 20.0;
}

bool PostDelivery::isAvailable(const Order& order) const {
    return order.getTotalWeight().getValue() <= 10.0;
}