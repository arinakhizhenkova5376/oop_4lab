#include "Commands.h"
#include "StoreFacade.h"

CommandResult AddProductCommand::execute(StoreFacade& facade) {
    return facade.addProduct(factoryType_, id_, name_, price_, quantity_, weight_);
}

CommandResult UpdatePriceCommand::execute(StoreFacade& facade) {
    return facade.updateProductPrice(productId_, newPrice_);
}

CommandResult UpdateQuantityCommand::execute(StoreFacade& facade) {
    return facade.updateProductQuantity(productId_, delta_);
}

CommandResult TransferProductCommand::execute(StoreFacade& facade) {
    return facade.transferProduct(productId_, targetWarehouse_);
}

CommandResult RemoveProductCommand::execute(StoreFacade& facade) {
    return facade.removeProduct(productId_);
}

CommandResult CreateOrderCommand::execute(StoreFacade& facade) {
    return facade.createOrder(customer_, region_, items_, deliveryType_, discountTypes_);
}

CommandResult ConfirmPaymentCommand::execute(StoreFacade& facade) {
    return facade.confirmPayment(orderId_);
}

CommandResult ShipOrderCommand::execute(StoreFacade& facade) {
    return facade.shipOrder(orderId_);
}

CommandResult DeliverOrderCommand::execute(StoreFacade& facade) {
    return facade.deliverOrder(orderId_);
}

CommandResult CancelOrderCommand::execute(StoreFacade& facade) {
    return facade.cancelOrder(orderId_);
}

CommandResult ListProductsCommand::execute(StoreFacade& facade) {
    return facade.listProducts(warehouseName_);
}

CommandResult ListOrdersCommand::execute(StoreFacade& facade) {
    return facade.listOrders();
}

CommandResult ShowStatsCommand::execute(StoreFacade& facade) {
    return facade.showStatistics();
}

SetLoggerCommand::SetLoggerCommand(const std::string& type, const std::string& filename) : type_(type), filename_(filename) {}

CommandResult SetLoggerCommand::execute(StoreFacade& facade) {
    return facade.setLogger(type_, filename_);
}

SetFormatCommand::SetFormatCommand(const std::string& formatType) : formatType_(formatType) {}

CommandResult SetFormatCommand::execute(StoreFacade& facade) {
    return facade.setFormat(formatType_);
}