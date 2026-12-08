#include "Warehouse.h"
#include <stdexcept>
#include <utility>
#include <sstream>

Warehouse::Warehouse(size_t maxSize) : maxSize_(maxSize) {
    if (maxSize == 0) {
        throw std::invalid_argument("размер склада должен быть строго больше нуля");
    }
}

Warehouse::Warehouse(const Warehouse& other) : reserved_(other.reserved_), maxSize_(other.maxSize_), logger_(other.logger_) {
    for (size_t i = 0; i < other.products_.size(); ++i) {
        products_.push_back(other.products_[i]->clone());
    }
}

Warehouse& Warehouse::operator=(const Warehouse& other) {
    if (this == &other) return *this;
    products_.clear();
    reserved_ = other.reserved_;
    maxSize_ = other.maxSize_;
    logger_ = other.logger_;
    for (size_t i = 0; i < other.products_.size(); ++i) {
        products_.push_back(other.products_[i]->clone());
    }
    return *this;
}

Warehouse::Warehouse(Warehouse&& other) noexcept
    : products_(std::move(other.products_)), reserved_(std::move(other.reserved_)), maxSize_(other.maxSize_), logger_(std::move(other.logger_)) {
    other.maxSize_ = 0;
}

Warehouse& Warehouse::operator=(Warehouse&& other) noexcept {
    if (this == &other) return *this;
    products_ = std::move(other.products_);
    reserved_ = std::move(other.reserved_);
    maxSize_ = other.maxSize_;
    logger_ = std::move(other.logger_);
    other.maxSize_ = 0;
    return *this;
}

Product* Warehouse::findMutableById(int id) {
    for (size_t i = 0; i < products_.size(); ++i) {
        if (products_[i]->getId() == id) return products_[i].get();
    }
    return nullptr;
}

void Warehouse::addProduct(std::unique_ptr<Product> product) {
    if (!product) throw std::invalid_argument("передан пустой указатель на товар");
    if (findById(product->getId()) != nullptr) {
        throw std::invalid_argument("товар с ID " + std::to_string(product->getId()) + " уже существует на складе");
    }
    if (products_.size() >= maxSize_) {
        throw std::overflow_error("превышен лимит вместимости склада!");
    }
    int addedId = product->getId();
    std::string addedName = product->getName();
    products_.push_back(std::move(product));

    if (logger_) {
        logger_->log("INFO", "WAREHOUSE", "Добавлен товар ID " + std::to_string(addedId) + " (" + addedName + ")");
    }
}

bool Warehouse::removeById(int id) {
    if (getReservedQuantity(id) > 0) {
        throw std::runtime_error("невозможно удалить товар с активным резервом под заказы");
    }
    for (auto it = products_.begin(); it != products_.end(); ++it) {
        if ((*it)->getId() == id) {
            reserved_.erase(id);
            products_.erase(it);
            if (logger_) {
                logger_->log("INFO", "WAREHOUSE", "Удалён товар ID " + std::to_string(id));
            }
            return true;
        }
    }
    return false;
}

bool Warehouse::removeByIndex(size_t index) {
    if (index >= products_.size()) return false;
    int id = products_[index]->getId();
    return removeById(id);
}

const Product* Warehouse::findById(int id) const {
    for (size_t i = 0; i < products_.size(); ++i) {
        if (products_[i]->getId() == id) return products_[i].get();
    }
    return nullptr;
}

std::vector<const Product*> Warehouse::findByCategory(const std::string& category) const {
    std::vector<const Product*> result;
    for (size_t i = 0; i < products_.size(); ++i) {
        if (products_[i]->getCategory() == category) result.push_back(products_[i].get());
    }
    return result;
}

std::vector<const Product*> Warehouse::findByPrice(const Price& price) const {
    std::vector<const Product*> result;
    for (size_t i = 0; i < products_.size(); ++i) {
        if (products_[i]->getPrice() == price) result.push_back(products_[i].get());
    }
    return result;
}

int Warehouse::getReservedQuantity(int id) const {
    auto it = reserved_.find(id);
    return (it != reserved_.end()) ? it->second : 0;
}

int Warehouse::getAvailableQuantity(int id) const {
    const Product* p = findById(id);
    if (!p) throw std::runtime_error("товар с ID " + std::to_string(id) + " не найден на складе");
    return p->getQuantity().getValue() - getReservedQuantity(id);
}

void Warehouse::reserveStock(int id, int qty) {
    if (qty <= 0) throw std::invalid_argument("количество для резервирования должно быть > 0");
    int available = getAvailableQuantity(id);
    if (available < qty) {
        throw std::runtime_error("недостаточно доступного товара ID " + std::to_string(id) + " (доступно: " + std::to_string(available) + ", запрошено: " + std::to_string(qty) + ")");
    }
    reserved_[id] += qty;
    if (logger_) {
        logger_->log("INFO", "WAREHOUSE", "Зарезервировано " + std::to_string(qty) + " шт. товара ID " + std::to_string(id));
    }
}

void Warehouse::releaseReserve(int id, int qty) {
    if (qty <= 0) return;
    auto it = reserved_.find(id);
    if (it == reserved_.end() || it->second < qty) {
        throw std::logic_error("попытка освободить больше резерва, чем зарезервировано для ID " + std::to_string(id));
    }
    it->second -= qty;
    if (it->second == 0) reserved_.erase(it);
    if (logger_) {
        logger_->log("INFO", "WAREHOUSE", "Снят резерв " + std::to_string(qty) + " шт. товара ID " + std::to_string(id));
    }
}

void Warehouse::commitReserve(int id, int qty) {
    if (qty <= 0) return;
    Product* p = findMutableById(id);
    if (!p) throw std::runtime_error("товар с ID " + std::to_string(id) + " не найден при списании");
    releaseReserve(id, qty);
    p->changeQuantity(-qty);
    if (logger_) {
        logger_->log("INFO", "WAREHOUSE", "Списано " + std::to_string(qty) + " шт. товара ID " + std::to_string(id));
    }
}

void Warehouse::updateProductPrice(int id, const Price& newPrice) {
    Product* p = findMutableById(id);
    if (!p) throw std::runtime_error("товар с ID " + std::to_string(id) + " не найден");
    Price oldPrice = p->getPrice();
    p->setPrice(newPrice);
    if (logger_) {
        logger_->log("INFO", "PRICE", "Цена товара ID " + std::to_string(id) + " изменена: " + oldPrice.toString() + " -> " + newPrice.toString());
    }
}

void Warehouse::updateProductQuantity(int id, int delta) {
    Product* p = findMutableById(id);
    if (!p) throw std::runtime_error("товар с ID " + std::to_string(id) + " не найден");
    int newPhysical = p->getQuantity().getValue() + delta;
    if (newPhysical < getReservedQuantity(id)) {
        throw std::runtime_error("нельзя уменьшить физический остаток ниже зарезервированного (" + std::to_string(getReservedQuantity(id)) + " шт.)");
    }
    p->changeQuantity(delta);
    if (logger_) {
        logger_->log("INFO", "WAREHOUSE", "Изменён остаток товара ID " + std::to_string(id) + " на " + std::to_string(delta));
    }
}

std::string Warehouse::toString() const {
    std::stringstream ss;
    ss << "Warehouse (" << products_.size() << "/" << maxSize_ << "):\n";
    for (size_t i = 0; i < products_.size(); ++i) {
        ss << "  " << products_[i]->toString() << " [резерв: " << getReservedQuantity(products_[i]->getId()) << "]\n";
    }
    return ss.str();
}

std::ostream& operator<<(std::ostream& os, const Warehouse& warehouse) {
    os << warehouse.toString();
    return os;
}