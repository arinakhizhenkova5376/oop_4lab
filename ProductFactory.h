#pragma once
#include <memory>
#include <string>
#include "Product.h"

class ProductFactory {
public:
    virtual ~ProductFactory() = default;
    virtual std::unique_ptr<Product> createProduct(int id, const std::string& name, Price price, Quantity quantity, Weight weight) = 0;
};

class SmartphoneFactory : public ProductFactory {
public:
    std::unique_ptr<Product> createProduct(int id, const std::string& name, Price price, Quantity quantity, Weight weight) override {
        return std::make_unique<Smartphone>(id, name, price, quantity, weight);
    }
};

class LaptopFactory : public ProductFactory {
public:
    std::unique_ptr<Product> createProduct(int id, const std::string& name, Price price, Quantity quantity, Weight weight) override {
        return std::make_unique<Laptop>(id, name, price, quantity, weight);
    }
};

class TShirtFactory : public ProductFactory {
public:
    std::unique_ptr<Product> createProduct(int id, const std::string& name, Price price, Quantity quantity, Weight weight) override {
        return std::make_unique<TShirt>(id, name, price, quantity, weight);
    }
};

class JacketFactory : public ProductFactory {
public:
    std::unique_ptr<Product> createProduct(int id, const std::string& name, Price price, Quantity quantity, Weight weight) override {
        return std::make_unique<Jacket>(id, name, price, quantity, weight);
    }
};

class MilkFactory : public ProductFactory {
public:
    std::unique_ptr<Product> createProduct(int id, const std::string& name, Price price, Quantity quantity, Weight weight) override {
        return std::make_unique<Milk>(id, name, price, quantity, weight);
    }
};

class BreadFactory : public ProductFactory {
public:
    std::unique_ptr<Product> createProduct(int id, const std::string& name, Price price, Quantity quantity, Weight weight) override {
        return std::make_unique<Bread>(id, name, price, quantity, weight);
    }
};