
#include "ARPHandler.h"
#include <map>

// Handler 1: Verifica o cache ARP - tabela
class ARPCacheHandler : public ARPHandler {
private:
    std::map<std::string, std::string> cache = {
        {"192.168.1.10", "00:A0:C9:14:C3:54"},
        {"192.168.1.20", "00:B0:D0:11:F2:66"}
    };

public:
    bool handle(ARPRequest& request) const override {
        std::cout << "-> ARPCacheHandler: Consultando o cache local para " << request.targetIP << "..." << std::endl;
        
        if (cache.count(request.targetIP)) {
            request.resolvedMAC = cache.at(request.targetIP);
            std::cout << "   [SUCESSO] MAC encontrado no cache: " << request.resolvedMAC << std::endl;
            return true; // MAC resolvido, a cadeia para
        }

        std::cout << "   [FALHA] MAC NAO encontrado no cache. Passando para o proximo elo." << std::endl;
        
        if (next_handler_) {
            return next_handler_->handle(request);
        }
        return false;
    }
};

// Handler 2: Verifica mapeamentos estáticos
class StaticMappingHandler : public ARPHandler {
private:
    std::map<std::string, std::string> static_mappings = {
        {"192.168.1.254", "AA:BB:CC:DD:EE:FF"} 
    };
public:
    bool handle(ARPRequest& request) const override {
        std::cout << "-> StaticMappingHandler: Verificando mapeamentos estaticos..." << std::endl;
        
        if (static_mappings.count(request.targetIP)) {
            request.resolvedMAC = static_mappings.at(request.targetIP);
            std::cout << "   [SUCESSO] MAC encontrado em mapeamento estatico: " << request.resolvedMAC << std::endl;
            return true;
        }

        std::cout << "   [FALHA] Sem mapeamento estatico. Passando para o proximo elo." << std::endl;
        
        if (next_handler_) {
            return next_handler_->handle(request);
        }
        return false;
    }
};

// Handler 3: Envia broadcast ARP - recurso final
class ARPBroadcastHandler : public ARPHandler {
public:
    bool handle(ARPRequest& request) const override {
        std::cout << "-> ARPBroadcastHandler: Nenhum MAC encontrado. Emitindo pacote ARP Broadcast..." << std::endl;
        
        // Simulação: o broadcast tem sucesso em redes locais - dispositivo responde
        if (request.targetIP.substr(0, 9) == "192.168.1") {
            request.resolvedMAC = "FE:DC:BA:98:76:54";
            std::cout << "   [SUCESSO] Resposta ARP recebida! MAC: " << request.resolvedMAC << std::endl;
            // Na vida real, o MAC seria agora adicionado ao cache para futuras consultas.
            return true;
        }

        std::cout << "   [FALHA] Sem resposta ARP apos timeout. Host inacessivel." << std::endl;
        return false;
    }
};