#include "Discounts.h"
#include "Order.h"
#include "OrderItem.h"

void PercentDiscount::apply(Order& order) const {
    int64_t discountKop = (order.getItemsSubtotal().getKopecks() * 10) / 100;
    order.addDiscountAmount(Price(discountKop));
}

void CashbackDiscount::apply(Order& order) const {
    int64_t bonusKop = (order.getItemsSubtotal().getKopecks() * 5) / 100;
    order.addBonus(Price(bonusKop));
}

void FreeDeliveryDiscount::apply(Order& order) const {
    order.setDeliveryCost(Price(0));
}

void GiftDiscount::apply(Order& order) const {
    auto giftType = ProductType::getType("Gift", 0.1, 0.0);
    auto giftItem = std::make_shared<OrderItem>(0, "Подарок от магазина", 1, Price(0), Weight(0.1), giftType);
    order.addItem(giftItem);
}