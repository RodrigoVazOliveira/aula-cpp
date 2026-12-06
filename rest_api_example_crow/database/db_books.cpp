#include "../includes/db_books.hpp"
#include "../models/author.hpp"
#include <pqxx/pqxx>
#include <iostream>

pqxx::connection *db::connect()
{
  std::cout << " Criando conexao com banco de dados\n";
  try
  {
    pqxx::connection *connection = new pqxx::connection(POSTGRESQL_CONNECTION_CONFIG);

    return connection;
  }
  catch (std::exception const &e)
  {
    std::cerr << "Ocorreu um problema: " << e.what() << "\n";

    throw e;
  }
}

void db::disconnect(pqxx::connection *connection)
{
  std::cout << " Desconectando do banco de dados\n";
  try
  {
    connection->close();
    delete connection;
    std::cout << "Conexao com banco de dados fechada\n";
  }
  catch (std::exception const &e)
  {
    std::cerr << "Ocorreu um problema: " << e.what() << "\n";

    throw e;
  }
}

bool db::create_table(pqxx::connection* connection) {
    std::string sql_command = "CREATE TABLE IF NOT EXISTS author ("
                "id UUID DEFAULT gen_random_uuid(),"
                "name VARCHAR(150) NOT NULL,"
                 "PRIMARY KEY (id) );";
    try {
        pqxx::work transaction(*connection);
        transaction.exec(sql_command);
        transaction.commit();
        std::cout << "Tabela author criado com sucesso!";
    } catch (const std::exception& e) {
        std::cerr << "Erro ao tentar criar a tabela author: " << e.what() << "\n";

        return false;
    }

    return true;
}

model::Author db::create_author(
  const model::Author& author,
  pqxx::connection *connection) {
    const std::string sql = "INSERT INTO author (name) VALUES ($1) RETURNING id;";
    pqxx::work tx(*connection);
    try {
        auto result = tx.exec(sql, pqxx::params(author.get_name()));
        
        model::Author author_created = model::Author(
                result[0]["id"].as<std::string>(), 
                author.get_name()
                );

        tx.commit();

        return author_created;
    } catch (const std::exception& e) {
        std::cerr << "Ocorreu um problema ao tentar inserir um novo author" 
            << e.what() << "\n";
        throw e;   
    }
}