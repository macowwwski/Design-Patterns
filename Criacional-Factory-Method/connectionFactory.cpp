// Implementações da fábrica 

#include "connectionFactory.h"

// Implementação do Factory Method para o servidor de dev com MySQL
std::unique_ptr<DatabaseConnection> DevServerFactory::createConnection() const {
    return std::make_unique<MySQLConnection>();
}

// Implementação do Factory Method para o servidor de produção com PostgreSQL
std::unique_ptr<DatabaseConnection> ProductionServerFactory::createConnection() const {
    return std::make_unique<PostgreSQLConnection>();
}