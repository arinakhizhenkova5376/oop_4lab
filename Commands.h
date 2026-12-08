#pragma once
#include <string>
#include <vector>
#include <utility>
#include "Attributes.h"

class StoreFacade;

struct OrderItemRequest {
    int productId;
    int quantity;
};

struct CommandResult {
    bool success;
    std::string message;

    static CommandResult ok(const std::string& msg = "операция выполнена успешно.") {
        return {true, msg};
    }

    static CommandResult fail(const std::string& err) {
        return {false, "ошибка: " + err};
    }
};

class ICommand {
public:
    virtual ~ICommand() = default;
    virtual CommandResult execute(StoreFacade& facade) = 0;
    virtual std::string getName() const = 0;
};

class AddProductCommand : public ICommand {
private:
    std::string factoryType_;
    int id_;
    std::string name_;
    Price price_;
    Quantity quantity_;
    Weight weight_;

public:
    AddProductCommand(std::string factoryType, int id, std::string name, Price price, Quantity quantity, Weight weight) : factoryType_(std::move(factoryType)), id_(id), name_(std::move(name)), price_(price), quantity_(quantity), weight_(weight) {}

    CommandResult execute(StoreFacade& facade) override;
    std::string getName() const override { return "add_product"; }
};

class UpdatePriceCommand : public ICommand {
private:
    int productId_;
    Price newPrice_;

public:
    UpdatePriceCommand(int productId, Price newPrice) : productId_(productId), newPrice_(newPrice) {}

    CommandResult execute(StoreFacade& facade) override;
    std::string getName() const override { return "set_price"; }
};

class UpdateQuantityCommand : public ICommand {
private:
    int productId_;
    int delta_;

public:
    UpdateQuantityCommand(int productId, int delta) : productId_(productId), delta_(delta) {}

    CommandResult execute(StoreFacade& facade) override;
    std::string getName() const override { return "change_qty"; }
};

class TransferProductCommand : public ICommand {
private:
    int productId_;
    std::string targetWarehouse_;

public:
    TransferProductCommand(int productId, std::string targetWarehouse) : productId_(productId), targetWarehouse_(std::move(targetWarehouse)) {}

    CommandResult execute(StoreFacade& facade) override;
    std::string getName() const override { return "transfer_product"; }
};

class RemoveProductCommand : public ICommand {
private:
    int productId_;

public:
    explicit RemoveProductCommand(int productId) : productId_(productId) {}

    CommandResult execute(StoreFacade& facade) override;
    std::string getName() const override { return "remove_product"; }
};

class CreateOrderCommand : public ICommand {
private:
    std::string customer_;
    std::string region_;
    std::vector<OrderItemRequest> items_;
    std::string deliveryType_;
    std::vector<std::string> discountTypes_;

public:
    CreateOrderCommand(std::string customer, std::string region, std::vector<OrderItemRequest> items, std::string deliveryType, std::vector<std::string> discountTypes) : customer_(std::move(customer)), region_(std::move(region)), items_(std::move(items)), deliveryType_(std::move(deliveryType)), discountTypes_(std::move(discountTypes)) {}

    CommandResult execute(StoreFacade& facade) override;
    std::string getName() const override { return "create_order"; }
};

class ConfirmPaymentCommand : public ICommand {
private:
    int orderId_;

public:
    explicit ConfirmPaymentCommand(int orderId) : orderId_(orderId) {}

    CommandResult execute(StoreFacade& facade) override;
    std::string getName() const override { return "pay_order"; }
};

class ShipOrderCommand : public ICommand {
private:
    int orderId_;

public:
    explicit ShipOrderCommand(int orderId) : orderId_(orderId) {}

    CommandResult execute(StoreFacade& facade) override;
    std::string getName() const override { return "ship_order"; }
};

class DeliverOrderCommand : public ICommand {
private:
    int orderId_;

public:
    explicit DeliverOrderCommand(int orderId) : orderId_(orderId) {}

    CommandResult execute(StoreFacade& facade) override;
    std::string getName() const override { return "deliver_order"; }
};

class CancelOrderCommand : public ICommand {
private:
    int orderId_;

public:
    explicit CancelOrderCommand(int orderId) : orderId_(orderId) {}

    CommandResult execute(StoreFacade& facade) override;
    std::string getName() const override { return "cancel_order"; }
};

class ListProductsCommand : public ICommand {
private:
    std::string warehouseName_;

public:
    explicit ListProductsCommand(std::string warehouseName = "main") : warehouseName_(std::move(warehouseName)) {}

    CommandResult execute(StoreFacade& facade) override;
    std::string getName() const override { return "list_products"; }
};

class ListOrdersCommand : public ICommand {
public:
    CommandResult execute(StoreFacade& facade) override;
    std::string getName() const override { return "list_orders"; }
};

class ShowStatsCommand : public ICommand {
public:
    CommandResult execute(StoreFacade& facade) override;
    std::string getName() const override { return "stats"; }
};

class HelpCommand : public ICommand {
private:
    std::string helpText_;

public:
    explicit HelpCommand(std::string helpText) : helpText_(std::move(helpText)) {}

    CommandResult execute(StoreFacade&) override {
        return CommandResult::ok(helpText_);
    }
    std::string getName() const override { return "help"; }
};

class SetLoggerCommand : public ICommand {
private:
    std::string type_;
    std::string filename_;
public:
    SetLoggerCommand(const std::string& type, const std::string& filename = "");
    CommandResult execute(StoreFacade& facade) override;
    std::string getName() const override { return "set_logger"; }
};

class SetFormatCommand : public ICommand {
private:
    std::string formatType_;
public:
    explicit SetFormatCommand(const std::string& formatType);
    CommandResult execute(StoreFacade& facade) override;
    std::string getName() const override { return "set_format"; }
};