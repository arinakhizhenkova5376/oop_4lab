#pragma once
#include <memory>
#include <string>
#include <vector>
#include <utility>
#include "Commands.h"

class CommandHandler {
protected:
    std::shared_ptr<CommandHandler> nextHandler_;

public:
    virtual ~CommandHandler() = default;

    std::shared_ptr<CommandHandler> setNext(std::shared_ptr<CommandHandler> next) {
        nextHandler_ = std::move(next);
        return nextHandler_;
    }

    virtual std::unique_ptr<ICommand> handle(const std::vector<std::string>& tokens) const {
        if (nextHandler_) {
            return nextHandler_->handle(tokens);
        }
        return nullptr;
    }

    virtual std::string getHelp() const = 0;
};

std::vector<std::string> tokenizeInput(const std::string& line);

class WarehouseCommandHandler : public CommandHandler {
public:
    std::unique_ptr<ICommand> handle(const std::vector<std::string>& tokens) const override;
    std::string getHelp() const override;
};

class OrderCommandHandler : public CommandHandler {
public:
    std::unique_ptr<ICommand> handle(const std::vector<std::string>& tokens) const override;
    std::string getHelp() const override;
};

class QueryCommandHandler : public CommandHandler {
private:
    std::weak_ptr<CommandHandler> chainHead_;

public:
    void setChainHead(std::shared_ptr<CommandHandler> head) { chainHead_ = std::move(head); }
    std::unique_ptr<ICommand> handle(const std::vector<std::string>& tokens) const override;
    std::string getHelp() const override;
};

class CommandParser {
private:
    std::shared_ptr<CommandHandler> head_;

public:
    CommandParser();
    std::unique_ptr<ICommand> parse(const std::string& inputLine) const;
};