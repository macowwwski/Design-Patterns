// Teste ilustrativo


#include "connectionFactory.h"

void client(const ConnectionFactory& factory) {
    factory.databaseOperation();
}

int main() {
    std::cout << "AMBIENTE DE DESENVOLVIMENTO:" << std::endl;
    DevServerFactory devFactory;
    client(devFactory);
    std::cout << "--------------------------------\n" << std::endl;

    std::cout << "AMBIENTE DE PRODUÇÃO:" << std::endl;
    ProductionServerFactory prodFactory;
    client(prodFactory);
    
    return 0;
}