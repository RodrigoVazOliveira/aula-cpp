#include <crow.h>
#include <pqxx/pqxx>
#include "includes/routes.hpp"
#include "includes/db_books.hpp"


int main() {
    pqxx::connection *connection = db::connect();
    db::create_table(connection);
    crow::SimpleApp app;
    api::home(app);
    api::create_author(app, connection);
    app
      .port(18080)
      .multithreaded()
      .run();

    db::disconnect(connection);

    return 0;
}

