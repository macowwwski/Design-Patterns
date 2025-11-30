#include "ARPHandlers.cpp" 

void resolveMAC(ARPRequest& request, const ARPHandler& chainHead) {
    std::cout << "\n=============================================" << std::endl;
    std::cout << "Iniciando resolucao para IP: " << request.targetIP << std::endl;
    std::cout << "=============================================" << std::endl;
    
    bool resolved = chainHead.handle(request);

    if (resolved) {
        std::cout << "\n RESOLUCAO COMPLETA: MAC encontrado: " << request.resolvedMAC << std::endl;
    } else {
        std::cout << "\n RESOLUCAO COMPLETA: MAC NAO resolvido apos todos os metodos." << std::endl;
    }
}

int main() {
    // 1. Constrói a cadeia: Cache -> Estático -> Broadcast
    auto cacheHandler = std::make_unique<ARPCacheHandler>();
    auto staticHandler = std::make_unique<StaticMappingHandler>();
    auto broadcastHandler = std::make_unique<ARPBroadcastHandler>();

    cacheHandler->setNext(std::move(staticHandler))->setNext(std::move(broadcastHandler));

    const ARPHandler& arpChain = *cacheHandler;

    // Teste 1: MAC encontrado no Cache 
    ARPRequest req1("192.168.1.20");
    resolveMAC(req1, arpChain);

    // Teste 2: MAC encontrado em Mapeamento Estático
    ARPRequest req2("192.168.1.254");
    resolveMAC(req2, arpChain); 

    // Teste 3: MAC não encontrado no cache nem estático - dispara Bcast
    ARPRequest req3("192.168.1.55");
    resolveMAC(req3, arpChain); 

    return 0;
}