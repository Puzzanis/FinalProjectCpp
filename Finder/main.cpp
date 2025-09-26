#include <boost/beast/core.hpp>
#include <boost/beast/http.hpp>
#include <boost/beast/version.hpp>
#include <boost/asio/dispatch.hpp>
#include <boost/asio/strand.hpp>
#include <boost/config.hpp>
#include <algorithm>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <boost/locale.hpp>
#include <boost/beast.hpp>
#include <locale>

#include "src/HttpServer/server.h"
#include "src/ParseIniFile/parser_ini.h"
#include "../Spider/src/DB/database.h"


namespace beast = boost::beast;         // from <boost/beast.hpp>
namespace http = beast::http;           // from <boost/beast/http.hpp>
namespace net = boost::asio;            // from <boost/asio.hpp>
using tcp = boost::asio::ip::tcp;       // from <boost/asio/ip/tcp.hpp>

Database* Database::instance = nullptr;

std::string DataBaseHostName;
std::string DataBaseName;
std::string DataBaseUserName;
std::string DataBasePassword;
int DataBasePort;

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001); //UTF-8


    char buffer[MAX_PATH];
    GetCurrentDirectory(MAX_PATH, buffer);

    std::cout << std::string(buffer) + "\\configuration.ini" << std::endl;
    std::string path = std::string(buffer) + "\\configuration.ini";
    Parser parser(path.c_str());

    // Check command line arguments.
    auto host = parser.getValue<std::string>("Finder.Address");
    auto const address = net::ip::make_address(host);
    auto const port = static_cast<unsigned short>(parser.getValue<int>("Finder.Port"));
    auto const doc_root = std::make_shared<std::string>(".");

    DataBaseHostName = parser.getValue<std::string>("DataBase.HostName");
    DataBaseName = parser.getValue<std::string>("DataBase.DatabaseName");
    DataBaseUserName = parser.getValue<std::string>("DataBase.UserName");
    DataBasePassword = parser.getValue<std::string>("DataBase.Password");
    DataBasePort = parser.getValue<int>("DataBase.Port");

    int const threads = std::max<int>(1, 1);
    Database& db = Database::getInstance(DataBaseUserName, DataBasePassword, DataBaseName, DataBaseHostName, DataBasePort);
    //try {
    //    // Создадим подключение к базе данных
    //   
    //}
    //catch (const std::exception& ex) {
    //    std::cout << "Try to create tables in databse\n";
    //    std::string except = ex.what();
    //    std::cout << "\n" << except;
    //}

    // The io_context is required for all I/O
    net::io_context ioc{ threads };

    // Create and launch a listening port
    std::make_shared<listener>(
        db,
        ioc,
        tcp::endpoint{ address, port },
        doc_root)->run();

    // Run the I/O service on the requested number of threads
    std::vector<std::thread> v;
    v.reserve(threads - 1);

    for (int i = threads - 1; i > 0; --i) {
        v.emplace_back([&ioc] {ioc.run(); });
    }
    ioc.run();

    return EXIT_SUCCESS;
}