// Definição da interface e estrutura dos objetos

#ifndef DATABASE_CONNECTION_H 
#define DATABASE_CONNECTION_H
#include <iostream>
#include <string>

// Produto: conexão com SGBDs 
class DatabaseConnection {
public:
    virtual ~DatabaseConnection() = default;
    virtual void connect() const = 0;
    virtual void executeQuery(const std::string& query) const = 0;
};

// Produto concreto 1: conexão com MySQL 
class MySQLConnection : public DatabaseConnection {
public:
    void connect() const override;
    void executeQuery(const std::string& query) const override;
};

// Produto Concreto 2: conexão com PostgreSQL
class PostgreSQLConnection : public DatabaseConnection {
public:
    void connect() const override;
    void executeQuery(const std::string& query) const override;
};

#endif // DATABASE_CONNECTION_H