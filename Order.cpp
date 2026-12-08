#include "Order.h"
#include <algorithm>
#include <chrono>
#include <sstream>

Order::Order(int id, const std::string& customer, const std::string& region) : id_(id), customer_(customer), status_(OrderStatus::Pending), region_(region) {}

void Order::addItem(std::shared_ptr<OrderItem> item) {
    if (item) items_.push_back(std::move(item));
}

void Order::removeItem(int productId) {
    items_.erase(
        std::remove_if(items_.begin(), items_.end(), [productId](const std::shared_ptr<OrderItem>& item) {
            return item && item->getProductId() == productId;
        }),
        items_.end()
    );
}

Weight Order::getTotalWeight() const {
    double total = 0.0;
    for (const auto& item : items_) {
        if (item) total += item->getTotalWeight().getValue();
    }
    return Weight(total);
}

Price Order::getItemsSubtotal() const {
    int64_t sum = 0;
    for (const auto& item : items_) {
        if (item) sum += item->getTotalPrice().getKopecks();
    }
    return Price(sum);
}

Price Order::getTotalPrice() const {
    int64_t itemsSum = getItemsSubtotal().getKopecks();
    int64_t finalSum = itemsSum - discountAmount_.getKopecks() + deliveryCost_.getKopecks();
    return Price(finalSum > 0 ? finalSum : 0);
}

void Order::setStatus(OrderStatus newStatus) {
    if (status_ == newStatus) return;

    if (newStatus == OrderStatus::Paid) {
        paidAmount_ = getTotalPrice(); 
    }

    OrderStatus oldStatus = status_;
    status_ = newStatus;

    OrderEvent event{id_, oldStatus, newStatus, std::chrono::system_clock::now()};
    notify(event);
}

void Order::applyDiscount(const Discount& discount) {
    discount.apply(*this);
}

void Order::setDelivery(std::shared_ptr<Delivery> delivery) {
    delivery_ = std::move(delivery);
    deliveryCost_ = delivery_ ? delivery_->getCost(*this) : Price(0);
}

void Order::addDiscountAmount(Price amount) {
    discountAmount_ = discountAmount_ + amount;
}

void Order::addBonus(Price amount) {
    bonusBalance_ = bonusBalance_ + amount;
}

void Order::setDeliveryCost(Price cost) {
    deliveryCost_ = cost;
}

void Order::subscribe(std::shared_ptr<IObserver> observer) {
    if (observer) observers_.push_back(observer);
}

void Order::unsubscribe(std::shared_ptr<IObserver> observer) {
    observers_.erase(
        std::remove_if(observers_.begin(), observers_.end(), [&observer](const std::weak_ptr<IObserver>& weakObs) {
            auto locked = weakObs.lock();
            return !locked || locked == observer;
        }),
        observers_.end()
    );
}

void Order::notify(const OrderEvent& event) {
    for (auto it = observers_.begin(); it != observers_.end();) {
        if (auto obs = it->lock()) {
            obs->onOrderEvent(event);
            ++it;
        } else {
            it = observers_.erase(it);
        }
    }
}

std::string Order::toString() const {
    std::string statusStr;
    switch (status_) {
        case OrderStatus::Pending:   statusStr = "ожидает оплаты"; break;
        case OrderStatus::Paid:      statusStr = "оплачен"; break;
        case OrderStatus::Shipped:   statusStr = "отправлен"; break;
        case OrderStatus::Delivered: statusStr = "доставлен"; break;
        case OrderStatus::Cancelled: statusStr = "отменён"; break;
    }

    std::ostringstream oss;
    oss << "Order #" << id_ << " | клиент: " << customer_ << " | регион: " << region_ << " | статус: " << statusStr << " | позиций: " << items_.size() << " | вес: " << getTotalWeight().getValue() << " кг" << " | сумма: " << getTotalPrice().toString();
    if (status_ == OrderStatus::Paid || status_ == OrderStatus::Shipped || status_ == OrderStatus::Delivered) {
        oss << " (оплачено: " << paidAmount_.toString() << ")";
    }
    return oss.str();
}

Order& operator+(Order& order, const Discount& discount) {
    order.applyDiscount(discount);
    return order;
}

Order& operator<<(std::shared_ptr<Delivery> delivery, Order& order) {
    order.setDelivery(std::move(delivery));
    return order;
}

bool operator==(const Order& lhs, const Order& rhs) {
    return lhs.id_ == rhs.id_;
}

std::ostream& operator<<(std::ostream& os, const Order& order) {
    os << order.toString();
    return os;
}