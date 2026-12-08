#include "OrderItem.h"

std::unordered_map<std::string, std::shared_ptr<ProductType>> ProductType::pool_;

ProductType::ProductType(const std::string& category, double baseWeight, double basePrice) : category_(category), baseWeight_(baseWeight), basePrice_(basePrice) {}

std::shared_ptr<ProductType> ProductType::getType(const std::string& category, double baseWeight, double basePrice) {
    auto it = pool_.find(category);
    if (it != pool_.end()) {
        return it->second;
    }

    auto newType = std::make_shared<ProductType>(category, baseWeight, basePrice);
    pool_[category] = newType;
    return newType;
}


const std::string& ProductType::getCategory() const {
    return category_;
}

double ProductType::getBaseWeight() const {
    return baseWeight_;
}

double ProductType::getBasePrice() const {
    return basePrice_;
}