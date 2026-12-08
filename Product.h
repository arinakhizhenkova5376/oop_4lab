#pragma once
#include <string>
#include <memory>
#include <sstream>
#include "Attributes.h"

class Warehouse; 

class Product {
protected:
    int id_;
    std::string name_;
    Price price_;
    Quantity quantity_;
    Weight weight_;
    std::string category_;

public:
    Product(int id, const std::string& name, const Price& price, const Quantity& quantity, const Weight& weight, const std::string& category) : id_(id), name_(name), price_(price), quantity_(quantity), weight_(weight), category_(category) {}

    virtual ~Product() = default;

    virtual std::unique_ptr<Product> clone() const = 0;
    virtual void transferTo(Warehouse& other) = 0;

    void changeQuantity(int delta) { quantity_.change(delta); }
    void setPrice(const Price& newPrice) { price_ = newPrice; }

    int getId() const { return id_; }
    std::string getName() const { return name_; }
    std::string getCategory() const { return category_; }
    Price getPrice() const { return price_; }
    Quantity getQuantity() const { return quantity_; }
    Weight getWeight() const { return weight_; }

    std::string toString() const;
    friend std::ostream& operator<<(std::ostream& os, const Product& product);
};

class Electronics : public Product {
public: 
    using Product::Product;
};

class Clothing : public Product {
public: 
    using Product::Product;
};

class Food : public Product {
public: 
    using Product::Product;
};

class Smartphone : public Electronics {
public:
    Smartphone(int id, const std::string& name, const Price& price, const Quantity& quantity, const Weight& weight) : Electronics(id, name, price, quantity, weight, "electronics") {}
    std::unique_ptr<Product> clone() const override { return std::make_unique<Smartphone>(*this); }
    void transferTo(Warehouse& other) override; 
};

class Laptop : public Electronics {
public:
    Laptop(int id, const std::string& name, const Price& price, const Quantity& quantity, const Weight& weight) : Electronics(id, name, price, quantity, weight, "electronics") {}
    std::unique_ptr<Product> clone() const override { return std::make_unique<Laptop>(*this); }
    void transferTo(Warehouse& other) override; 
};

class TShirt : public Clothing {
public:
    TShirt(int id, const std::string& name, const Price& price, const Quantity& quantity, const Weight& weight) : Clothing(id, name, price, quantity, weight, "clothing") {}
    std::unique_ptr<Product> clone() const override { return std::make_unique<TShirt>(*this); }
    void transferTo(Warehouse& other) override;
};

class Jacket : public Clothing {
public:
    Jacket(int id, const std::string& name, const Price& price, const Quantity& quantity, const Weight& weight) : Clothing(id, name, price, quantity, weight, "clothing") {}
    std::unique_ptr<Product> clone() const override { return std::make_unique<Jacket>(*this); }
    void transferTo(Warehouse& other) override; 
};

class Milk : public Food {
public:
    Milk(int id, const std::string& name, const Price& price, const Quantity& quantity, const Weight& weight) : Food(id, name, price, quantity, weight, "food") {}
    std::unique_ptr<Product> clone() const override { return std::make_unique<Milk>(*this); }
    void transferTo(Warehouse& other) override; 
};

class Bread : public Food {
public:
    Bread(int id, const std::string& name, const Price& price, const Quantity& quantity, const Weight& weight) : Food(id, name, price, quantity, weight, "food") {}
    std::unique_ptr<Product> clone() const override { return std::make_unique<Bread>(*this); }
    void transferTo(Warehouse& other) override;
};