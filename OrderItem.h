#pragma once
#include <string>
#include <memory>
#include <unordered_map>
#include <stdexcept>
#include <utility>
#include "Attributes.h"

class ProductType {
private:
    std::string category_;
    double baseWeight_;
    double basePrice_;
    static std::unordered_map<std::string, std::shared_ptr<ProductType>> pool_;

public:
    ProductType(const std::string& category, double baseWeight, double basePrice);

    static std::shared_ptr<ProductType> getType(const std::string& category, double baseWeight = 1.0, double basePrice = 0.0);

    const std::string& getCategory() const;
    double getBaseWeight() const;
    double getBasePrice() const;
};

class OrderItem {
private:
    int productId_;
    std::string name_;
    int quantity_;
    Price unitPrice_;
    Weight unitWeight_;
    std::shared_ptr<ProductType> type_;

public:
    OrderItem(int productId, const std::string& name, int quantity, Price unitPrice, Weight unitWeight, std::shared_ptr<ProductType> type) : productId_(productId), name_(name), quantity_(quantity), unitPrice_(unitPrice), unitWeight_(unitWeight), type_(std::move(type)) {
        if (quantity_ <= 0) {
            throw std::invalid_argument("количество в строке заказа должно быть больше нуля");
        }
    }

    int getProductId() const { return productId_; }
    const std::string& getName() const { return name_; }
    int getQuantity() const { return quantity_; }
    Price getUnitPrice() const { return unitPrice_; }
    Weight getUnitWeight() const { return unitWeight_; }
    std::shared_ptr<ProductType> getType() const { return type_; }

    Weight getTotalWeight() const { return unitWeight_ * quantity_; }
    Price getTotalPrice() const { return unitPrice_ * quantity_; }
};
