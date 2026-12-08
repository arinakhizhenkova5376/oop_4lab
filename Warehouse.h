#pragma once
#include <vector>
#include <unordered_map>
#include <memory>
#include <string>
#include <iostream>
#include "Product.h"
#include "LoggingProxy.h"

class WarehouseIterator {
private:
    using VecIterator = std::vector<std::unique_ptr<Product>>::iterator;
    VecIterator current_;
    VecIterator end_;

public:
    WarehouseIterator(VecIterator begin, VecIterator end) : current_(begin), end_(end) {}

    Product& operator*() { return **current_; }
    const Product& operator*() const { return **current_; }

    Product* operator->() { return current_->get(); }
    const Product* operator->() const { return current_->get(); }

    WarehouseIterator& operator++() {
        if (current_ != end_) ++current_;
        return *this;
    }

    bool operator==(const WarehouseIterator& other) const { return current_ == other.current_; }
    bool operator!=(const WarehouseIterator& other) const { return current_ != other.current_; }
};

class Warehouse {
private:
    std::vector<std::unique_ptr<Product>> products_;
    std::unordered_map<int, int> reserved_;
    size_t maxSize_;
    std::shared_ptr<LoggingProxy> logger_;

    Product* findMutableById(int id);

public:
    explicit Warehouse(size_t maxSize);
    ~Warehouse() = default;

    Warehouse(const Warehouse& other);
    Warehouse& operator=(const Warehouse& other);
    Warehouse(Warehouse&& other) noexcept;
    Warehouse& operator=(Warehouse&& other) noexcept;

    void setLogger(std::shared_ptr<LoggingProxy> logger) { logger_ = logger; }

    void addProduct(std::unique_ptr<Product> product);
    bool removeById(int id);
    bool removeByIndex(size_t index);

    const Product* findById(int id) const;
    std::vector<const Product*> findByCategory(const std::string& category) const;
    std::vector<const Product*> findByPrice(const Price& price) const;

    int getAvailableQuantity(int id) const;
    int getReservedQuantity(int id) const;
    void reserveStock(int id, int qty);
    void releaseReserve(int id, int qty);
    void commitReserve(int id, int qty);

    void updateProductPrice(int id, const Price& newPrice);
    void updateProductQuantity(int id, int delta);

    WarehouseIterator begin() { return WarehouseIterator(products_.begin(), products_.end()); }
    WarehouseIterator end() { return WarehouseIterator(products_.end(), products_.end()); }
    WarehouseIterator begin() const { return WarehouseIterator(const_cast<std::vector<std::unique_ptr<Product>>&>(products_).begin(), const_cast<std::vector<std::unique_ptr<Product>>&>(products_).end()); }
    WarehouseIterator end() const { return WarehouseIterator(const_cast<std::vector<std::unique_ptr<Product>>&>(products_).end(), const_cast<std::vector<std::unique_ptr<Product>>&>(products_).end()); }

    size_t getCurrentSize() const { return products_.size(); }
    size_t getMaxSize() const { return maxSize_; }

    std::string toString() const;
    friend std::ostream& operator<<(std::ostream& os, const Warehouse& warehouse);
};