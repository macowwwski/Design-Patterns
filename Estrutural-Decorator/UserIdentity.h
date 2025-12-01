#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <memory>

// Componente 
class UserIdentity {
public:
    virtual ~UserIdentity() = default;
    virtual std::string getUsername() const = 0;
    virtual bool canAccess(const std::string& resource) const = 0;
    virtual std::vector<std::string> getPermissions() const = 0;
};

// Componente Concreto Base - o usuário mais "simples"
class BasicUser : public UserIdentity {
private:
    std::string username_;
public:
    BasicUser(const std::string& name) : username_(name) {}

    std::string getUsername() const override {
        return username_;
    }

    // Só tem acesso a recursos públicos
    bool canAccess(const std::string& resource) const override {
        if (resource == "PUBLIC") {
            return true;
        }
        return false;
    }

    std::vector<std::string> getPermissions() const override {
        return {"PUBLIC_ACCESS"};
    }
};
