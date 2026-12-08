#include "Handlers.h"
#include <sstream>
#include <stdexcept>
#include <cctype>

std::vector<std::string> tokenizeInput(const std::string& line) {
    std::vector<std::string> tokens;
    std::string current;
    bool inQuotes = false;

    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == '"') {
            inQuotes = !inQuotes;
        } else if (std::isspace(static_cast<unsigned char>(c)) && !inQuotes) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current += c;
        }
    }
    if (!current.empty()) tokens.push_back(current);
    return tokens;
}

namespace {

std::vector<std::string> splitStr(const std::string& s, char delimiter) {
    std::vector<std::string> result;
    std::stringstream ss(s);
    std::string item;
    while (std::getline(ss, item, delimiter)) {
        if (!item.empty()) result.push_back(item);
    }
    return result;
}

}

std::unique_ptr<ICommand> WarehouseCommandHandler::handle(const std::vector<std::string>& tokens) const {
    if (tokens.at(0) == "add" && tokens.size() >= 2 && tokens.at(1) == "product") {
        if (tokens.size() != 8) {
            throw std::invalid_argument("синтаксис: add product <type> <id> <name> <price> <qty> <weight>");
        }
        int id = std::stoi(tokens.at(3));
        Price price = Price::fromRubles(std::stod(tokens.at(5)));
        Quantity qty(std::stoi(tokens.at(6)));
        Weight weight(std::stod(tokens.at(7)));
        return std::make_unique<AddProductCommand>(tokens.at(2), id, tokens.at(4), price, qty, weight);
    }

    if ((tokens.at(0) == "update" || tokens.at(0) == "change") && tokens.size() >= 2 && tokens.at(1) == "price") {
        if (tokens.size() != 4) {
            throw std::invalid_argument("синтаксис: update/change price <id> <new_price>");
        }
        int id = std::stoi(tokens.at(2));
        Price price = Price::fromRubles(std::stod(tokens.at(3)));
        return std::make_unique<UpdatePriceCommand>(id, price);
    }

    if (tokens.at(0) == "update" && tokens.size() >= 2 && tokens.at(1) == "qty") {
        if (tokens.size() != 4) {
            throw std::invalid_argument("синтаксис: update qty <id> <delta>");
        }
        int id = std::stoi(tokens.at(2));
        int delta = std::stoi(tokens.at(3));
        return std::make_unique<UpdateQuantityCommand>(id, delta);
    }

    if (tokens.at(0) == "transfer") {
        if (tokens.size() != 3) {
            throw std::invalid_argument("синтаксис: transfer <id> <main|secondary>");
        }
        int id = std::stoi(tokens.at(1));
        return std::make_unique<TransferProductCommand>(id, tokens.at(2));
    }

    if (tokens.at(0) == "remove" && tokens.size() >= 2 && tokens.at(1) == "product") {
        if (tokens.size() != 3) {
            throw std::invalid_argument("синтаксис: remove product <id>");
        }
        int id = std::stoi(tokens.at(2));
        return std::make_unique<RemoveProductCommand>(id);
    }

    return CommandHandler::handle(tokens);
}

std::string WarehouseCommandHandler::getHelp() const {
    return "  add product <type> <id> <name> <price> <qty> <weight>\n"
           "  update/change price <id> <new_price>\n"
           "  update qty <id> <delta>\n"
           "  transfer <id> <main|secondary>\n"
           "  remove product <id>";
}

std::unique_ptr<ICommand> OrderCommandHandler::handle(const std::vector<std::string>& tokens) const {
    if (tokens.at(0) == "create" && tokens.size() >= 2 && tokens.at(1) == "order") {
        if (tokens.size() != 7) {
            throw std::invalid_argument("синтаксис: create order <customer> <region> <id1:qty1,id2:qty2> <delivery> <discounts>");
        }
        std::vector<OrderItemRequest> items;
        auto rawItems = splitStr(tokens.at(4), ',');
        for (size_t i = 0; i < rawItems.size(); ++i) {
            auto parts = splitStr(rawItems.at(i), ':');
            if (parts.size() != 2) {
                throw std::invalid_argument("неверный формат позиции '" + rawItems.at(i) + "'");
            }
            items.push_back({std::stoi(parts.at(0)), std::stoi(parts.at(1))});
        }
        if (items.empty()) {
            throw std::invalid_argument("список позиций заказа пуст");
        }

        std::vector<std::string> discounts;
        if (tokens.at(6) != "none") {
            discounts = splitStr(tokens.at(6), ',');
        }

        return std::make_unique<CreateOrderCommand>(tokens.at(2), tokens.at(3), items, tokens.at(5), discounts);
    }

    if (tokens.size() == 3 && tokens.at(1) == "order") {
        int orderId = std::stoi(tokens.at(2));
        if (tokens.at(0) == "pay")     return std::make_unique<ConfirmPaymentCommand>(orderId);
        if (tokens.at(0) == "ship")    return std::make_unique<ShipOrderCommand>(orderId);
        if (tokens.at(0) == "deliver") return std::make_unique<DeliverOrderCommand>(orderId);
        if (tokens.at(0) == "cancel")  return std::make_unique<CancelOrderCommand>(orderId);
    }

    return CommandHandler::handle(tokens);
}

std::string OrderCommandHandler::getHelp() const {
    return "  create order <customer> <region> <id1:qty1,id2:qty2> <delivery> <discounts>\n"
           "  pay/ship/deliver/cancel order <order_id>";
}

std::unique_ptr<ICommand> QueryCommandHandler::handle(const std::vector<std::string>& tokens) const {
    if (tokens.at(0) == "set_logger") {
        if (tokens.size() < 2 || tokens.size() > 3) {
            throw std::invalid_argument("синтаксис: set_logger <console|file|null> [filename]");
        }
        std::string filename = (tokens.size() == 3) ? tokens.at(2) : "";
        return std::make_unique<SetLoggerCommand>(tokens.at(1), filename);
    }

    if (tokens.at(0) == "set_format") {
        if (tokens.size() != 2) {
            throw std::invalid_argument("синтаксис: set_format <text|json|csv>");
        }
        return std::make_unique<SetFormatCommand>(tokens.at(1));
    }

    if (tokens.at(0) == "show" && tokens.size() == 2 && tokens.at(1) == "warehouse") {
        return std::make_unique<ListProductsCommand>("main");
    }

    if (tokens.at(0) == "list" && tokens.size() >= 2 && tokens.at(1) == "products") {
        std::string wh = (tokens.size() >= 3) ? tokens.at(2) : "main";
        return std::make_unique<ListProductsCommand>(wh);
    }

    if (tokens.at(0) == "list" && tokens.size() == 2 && tokens.at(1) == "orders") {
        return std::make_unique<ListOrdersCommand>();
    }

    if (tokens.at(0) == "stats" && tokens.size() == 1) {
        return std::make_unique<ShowStatsCommand>();
    }

        if (tokens.at(0) == "help" && tokens.size() == 1) {
        std::string fullHelp = "Доступные команды магазина:\n"
            "  add product <type> <id> <name> <price> <qty> <weight>\n"
            "  update/change price <id> <new_price>\n"
            "  update qty <id> <delta>\n"
            "  transfer <id> <main|secondary>\n"
            "  remove product <id>\n"
            "  create order <customer> <region> <id1:qty1,id2:qty2> <delivery> <discounts>\n"
            "  pay/ship/deliver/cancel order <order_id>\n"
            "  set_logger <console|file|null> [filename]\n"
            "  set_format <text|json|csv>\n"
            "  show warehouse\n"
            "  list products [main|secondary]\n"
            "  list orders\n"
            "  stats\n"
            "  help\n"
            "  exit";
        return std::make_unique<HelpCommand>(fullHelp);
    }

    return CommandHandler::handle(tokens);
}

std::string QueryCommandHandler::getHelp() const {
    return "  set_logger <console|file|null> [filename]\n"
           "  set_format <text|json|csv>\n"
           "  show warehouse\n"
           "  list products [main|secondary]\n"
           "  list orders\n"
           "  stats\n"
           "  help\n"
           "  exit";
}

CommandParser::CommandParser() {
    auto whHandler = std::make_shared<WarehouseCommandHandler>();
    auto orderHandler = std::make_shared<OrderCommandHandler>();
    auto queryHandler = std::make_shared<QueryCommandHandler>();

    whHandler->setNext(orderHandler)->setNext(queryHandler);
    queryHandler->setChainHead(whHandler);

    head_ = whHandler;
}

std::unique_ptr<ICommand> CommandParser::parse(const std::string& inputLine) const {
    auto tokens = tokenizeInput(inputLine);
    if (tokens.empty()) return nullptr;
    return head_->handle(tokens);
}