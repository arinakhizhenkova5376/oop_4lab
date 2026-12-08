#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "Attributes.h"
#include "Product.h"
#include "ProductFactory.h"
#include "Warehouse.h"
#include "Order.h"
#include "OrderManager.h"
#include "OrderMediator.h"
#include "StoreFacade.h"
#include "Handlers.h"
#include "LoggingProxy.h"

void runCmd(StoreFacade& facade, CommandParser& parser, const std::string& line) {
    std::cout << "\n> " << line << "\n";
    facade.logUserAction(line);
    try {
        auto cmd = parser.parse(line);
        if (!cmd) {
            std::string err = "неизвестная команда. Введите 'help'.";
            facade.reportError(err);
            std::cout << "[ОШИБКА] " << err << "\n";
            return;
        }
        CommandResult res = cmd->execute(facade);
        if (res.success) {
            std::cout << "[OK] " << res.message << "\n";
        } else {
            std::cout << "[ОШИБКА] " << res.message << "\n";
        }
    } catch (const std::exception& e) {
        facade.reportError(e.what());
        std::cout << "[ОШИБКА] " << e.what() << "\n";
    }
}

int main() {
    setlocale(LC_ALL, "");

    auto logger = std::make_shared<LoggingProxy>();
    auto mainWh = std::make_shared<Warehouse>(50);
    auto secWh = std::make_shared<Warehouse>(50);
    auto orderMgr = std::make_shared<OrderManager>(20);
    auto mediator = std::make_shared<OrderMediator>(mainWh, orderMgr);

    StoreFacade facade(mainWh, secWh, orderMgr, mediator, logger);
    CommandParser parser;

    std::cout << "ДЕМОНСТРАЦИОННЫЕ СЦЕНАРИИ (ЛАБОРАТОРНАЯ РАБОТА №4)\n";

    std::cout << "\nСценарий 1: Консоль + Text\n";
    runCmd(facade, parser, "set_logger console");
    runCmd(facade, parser, "set_format text");
    runCmd(facade, parser, "add product smartphone 100 Smartphone 25000 5 0.2");
    runCmd(facade, parser, "add product laptop 101 Laptop 60000 3 1.8");
    runCmd(facade, parser, "create order \"Иван\" \"Москва\" 100:2 courier none");

    std::cout << "\nСценарий 2: Файл (logs.json) + JSON\n";
    runCmd(facade, parser, "set_logger file logs.json");
    runCmd(facade, parser, "set_format json");
    runCmd(facade, parser, "change price 101 55000");

    std::cout << "\nСценарий 3: Ошибка + NullLogger + возврат в Console\n";
    runCmd(facade, parser, "set_logger console");
    runCmd(facade, parser, "set_format text");
    runCmd(facade, parser, "ship order 1");       
    runCmd(facade, parser, "set_logger null");   
    runCmd(facade, parser, "cancel order 1");     
    runCmd(facade, parser, "set_logger console"); 
    runCmd(facade, parser, "stats");

    std::cout << "\nСценарий 4: Переключение форматов CSV и Text\n";
    runCmd(facade, parser, "set_format csv");
    runCmd(facade, parser, "show warehouse");
    runCmd(facade, parser, "set_format text");
    runCmd(facade, parser, "show warehouse");

    std::cout << "\nПроверка глубокого копирования Warehouse и operator<<\n";
    Warehouse copyWh = *mainWh; 
    copyWh.updateProductPrice(100, Price::fromRubles(99999)); 
    std::cout << "Оригинальный склад (цена товара 100 не изменилась):\n" << *mainWh;
    std::cout << "Скопированный склад (цена товара 100 изменилась):\n" << copyWh;

    std::cout << "\nИНТЕРАКТИВНЫЙ РЕЖИМ (введите 'help' или 'exit')\n";
    std::string input;
    while (true) {
        std::cout << "\nstore> ";
        if (!std::getline(std::cin, input)) break;
        if (input == "exit" || input == "quit") break;
        if (input.empty()) continue;

        runCmd(facade, parser, input);
    }

    return 0;
}