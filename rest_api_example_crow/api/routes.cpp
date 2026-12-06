#include <crow.h>
#include <iostream>
#include <pqxx/pqxx>
#include "../includes/routes.hpp"
#include "../includes/db_books.hpp"
#include "../models/author.hpp"

void api::home(crow::SimpleApp& simple_app) {
    CROW_ROUTE(simple_app, "/")([](){
        crow::json::wvalue x({{"message", "Hello World!"}});

        return x;
    });
}

void api::create_author(
        crow::SimpleApp& simple_app, 
        pqxx::connection *connection
    ) {
    CROW_ROUTE(simple_app, "/author")
        .methods(crow::HTTPMethod::POST)
          ([connection](const crow::request& req) {
            auto body = crow::json::load(req.body);
            if (!body || !body["name"]) 
                throw std::invalid_argument("Dados não preenchidos");
            
            const std::string name = body["name"].s();        
            const model::Author author = model::Author("", name);

            const model::Author new_author = db::create_author(
                author,
                connection
            );
            
            crow::response response(201);
            response.set_header("Content-Type", "application/json");
            
            crow::json::wvalue json_response;
            json_response["id"] = new_author.get_id();
            json_response["name"] = new_author.get_name();

            response.body = json_response.dump();
            
            return response;
        });
}

