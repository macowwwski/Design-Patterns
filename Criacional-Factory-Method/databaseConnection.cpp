// Implementação dos produtos definidos no .h de mesmo nome

#include "databaseConnection.h"

// Implementação para MySQL
void MySQLConnection::connect() const {
    std::cout << "Conectando ao MySQL... [Driver de Conexão: Padrão 8.0]" << std::endl;
}
void MySQLConnection::executeQuery(const std::string& query) const {
    std::cout << "MySQL: Executando query: '" << query << "'" << std::endl;
}

// Implementação para PostgreSQL
void PostgreSQLConnection::connect() const {
    std::cout << "Conectando ao PostgreSQL... [Driver de Conexão: LibPQ]" << std::endl;
}
void PostgreSQLConnection::executeQuery(const std::string& query) const {
    std::cout << "PostgreSQL: Executando query: '" << query << "'" << std::endl;
}