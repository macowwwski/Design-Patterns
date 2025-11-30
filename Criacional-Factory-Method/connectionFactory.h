// Interfaces da fábrica

#ifndef CONNECTION_FACTORY_H 
#define CONNECTION_FACTORY_H

#include "databaseConnection.h"
#include <memory>
#include <iostream> 

// Creator: fábrica de conexões
class ConnectionFactory {
public:
    virtual ~ConnectionFactory() = default;
    virtual std::unique_ptr<DatabaseConnection> createConnection() const = 0;

    void databaseOperation() const {
        std::unique_ptr<DatabaseConnection> conn = this->createConnection(); 

        std::cout << "--- Fluxo de Aplicacao Iniciado ---" << std::endl;
        conn->connect();
        
        conn->executeQuery("SELECT * FROM products WHERE stock < 10");
        conn->executeQuery("INSERT INTO orders (...) VALUES (...)");
        
        std::cout << "Fluxo de trabalho de persistencia concluido." << std::endl;
    }
};

// Criador concreto 1: servidor de desenvolvimento
class DevServerFactory : public ConnectionFactory {
public:
    std::unique_ptr<DatabaseConnection> createConnection() const override;
};

// Criador concreta 2: servidor de produção
class ProductionServerFactory : public ConnectionFactory {
public:
    std::unique_ptr<DatabaseConnection> createConnection() const override;
};

#endif // CONNECTION_FACTORY_H