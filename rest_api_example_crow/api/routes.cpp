#include <crow.h>
#include "../includes/routes.hpp"

void api::home(crow::SimpleApp& simple_app) {
    CROW_ROUTE(simple_app, "/")([](){
        crow::json::wvalue x({{"message", "Hello World!"}});

        return x;
    });
}

void api::create_author(crow::SimpleApp& simple_app) {
    CROW_ROUTE(simple_app, "/author")
i        .methods(crow::HTTPMethod::POST)
          ([](const crow::request& req) {
            auto body = crow::json::load(req.body);
            
        });
}

