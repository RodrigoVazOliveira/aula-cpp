#pragma once

#include <pqxx/pqxx>
#include "../models/author.hpp"

#define POSTGRESQL_CONNECTION_CONFIG "postgresql://books:books@localhost:5432/books"

namespace db {
    pqxx::connection *connect();
    void disconnect(pqxx::connection *connection);
    bool create_table(pqxx::connection *connection);

    model::Author create_author(const model::Author& author
            , pqxx::connection *connection);
}
// Authores


