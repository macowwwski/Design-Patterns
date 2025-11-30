
#include "ARPRequest.h"
#include <memory>

class ARPHandler {
protected:
    std::unique_ptr<ARPHandler> next_handler_; 

public:
    virtual ~ARPHandler() = default;

    // Vincula o próximo elo da lista encadeada
    ARPHandler* setNext(std::unique_ptr<ARPHandler> next) {
        next_handler_ = std::move(next);
        return next_handler_.get(); 
    }

    // O método de manipulação principal, que retorna true se o MAC foi resolvido.
    virtual bool handle(ARPRequest& request) const = 0;
};