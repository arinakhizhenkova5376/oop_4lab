#include <sstream>
#include "Product.h"
#include "Warehouse.h"

void Smartphone::transferTo(Warehouse& other) {
    other.addProduct(this->clone());
}

void Laptop::transferTo(Warehouse& other) {
    other.addProduct(this->clone());
}

void TShirt::transferTo(Warehouse& other) {
    other.addProduct(this->clone());
}

void Jacket::transferTo(Warehouse& other) {
    other.addProduct(this->clone());
}

void Milk::transferTo(Warehouse& other) {
    other.addProduct(this->clone());
}

void Bread::transferTo(Warehouse& other) {
    other.addProduct(this->clone());
}

std::string Product::toString() const {
    std::stringstream ss;
    ss << "Product [ID: " << id_ << "] " << name_ << " (" << category_ << ") - " << price_.toString() << ", кол-во: " << quantity_.getValue() << ", вес: " << weight_.getValue() << " кг";
    return ss.str();
}

std::ostream& operator<<(std::ostream& os, const Product& product) {
    os << product.toString();
    return os;
}