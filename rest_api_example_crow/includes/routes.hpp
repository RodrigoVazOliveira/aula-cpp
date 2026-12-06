#pragma once

#include <crow.h>
#include <pqxx/pqxx>

namespace api {
    void home(crow::SimpleApp& simple_app);
    void create_author(
            crow::SimpleApp& simple_app,
            pqxx::connection *connection);
}

