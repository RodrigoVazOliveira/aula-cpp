#include "../includes/db_books.hpp"
#include <pqxx/pqxx>
#include <iostream>
#include <string>

pqxx::connection *connect()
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

void disconnect(pqxx::connection *connection)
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

bool create_table(pqxx::connection* connection) {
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


