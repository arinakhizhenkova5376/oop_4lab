#pragma once
#include <cstdint>
#include <cmath>
#include <stdexcept>
#include <string>
#include <sstream>
#include <iomanip>

class Price {
private:
    int64_t kopecks_; 

public:
    Price() : kopecks_(0) {}
    explicit Price(int64_t kopecks) { setKopecks(kopecks); }

    static Price fromRubles(double rubles) {
        if (rubles < 0.0) {
            throw std::invalid_argument("цена не может быть отрицательной");
        }
        return Price(static_cast<int64_t>(std::llround(rubles * 100.0)));
    }

    int64_t getKopecks() const { return kopecks_; }
    
    void setKopecks(int64_t kopecks) {
        if (kopecks < 0) {
            throw std::invalid_argument("цена не может быть отрицательной");
        }
        kopecks_ = kopecks;
    }

    Price operator+(const Price& other) const { return Price(kopecks_ + other.kopecks_); }
    Price operator-(const Price& other) const {
        return Price(kopecks_ > other.kopecks_ ? kopecks_ - other.kopecks_ : 0);
    }
    Price operator*(int multiplier) const {
        if (multiplier < 0) throw std::invalid_argument("множитель цены не может быть отрицательным");
        return Price(kopecks_ * multiplier);
    }

    bool operator==(const Price& other) const { return kopecks_ == other.kopecks_; }
    bool operator!=(const Price& other) const { return kopecks_ != other.kopecks_; }

    std::string toString() const {
        int64_t rub = kopecks_ / 100;
        int64_t kop = kopecks_ % 100;
        std::ostringstream oss;
        oss << rub << "." << std::setw(2) << std::setfill('0') << kop << " руб.";
        return oss.str();
    }
};

class Quantity {
private:
    int value_;

public:
    Quantity() : value_(0) {}
    explicit Quantity(int val) { setValue(val); }

    int getValue() const { return value_; }
    void setValue(int val) {
        if (val < 0) throw std::invalid_argument("количество не может быть отрицательным");
        value_ = val;
    }

    void change(int delta) {
        if (value_ + delta < 0) {
            throw std::invalid_argument("итоговое количество товара не может стать отрицательным");
        }
        value_ += delta;
    }
};

class Weight {
private:
    double value_; 

public:
    Weight() : value_(0.0) {}
    explicit Weight(double val) { setValue(val); }

    double getValue() const { return value_; }
    void setValue(double val) {
        if (val < 0.0) throw std::invalid_argument("вес не может быть отрицательным");
        value_ = val;
    }

    Weight operator*(int multiplier) const {
        if (multiplier < 0) throw std::invalid_argument("множитель веса не может быть отрицательным");
        return Weight(value_ * multiplier);
    }
};