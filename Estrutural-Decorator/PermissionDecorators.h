#include "UserIdentity.h"
#include <memory>
#include <utility>

// Decorador Base 
class PermissionDecorator : public UserIdentity {
protected:
    std::unique_ptr<UserIdentity> wrapped_identity_;

public:
    PermissionDecorator(std::unique_ptr<UserIdentity> identity) 
        : wrapped_identity_(std::move(identity)) {}

    std::string getUsername() const override {
        return wrapped_identity_->getUsername();
    }
    bool canAccess(const std::string& resource) const override {
        return wrapped_identity_->canAccess(resource);
    }
    std::vector<std::string> getPermissions() const override {
        return wrapped_identity_->getPermissions();
    }
};

// Decorador Concreto 1 - Administrador
class AdminRoleDecorator : public PermissionDecorator {
public:
    AdminRoleDecorator(std::unique_ptr<UserIdentity> identity) 
        : PermissionDecorator(std::move(identity)) {}

    bool canAccess(const std::string& resource) const override {
        if (resource == "ADMIN_PANEL" || resource == "DELETE_RECORDS") {
            return true;
        }
        return PermissionDecorator::canAccess(resource); // Delega para o componente/decorator encapsulado
    }

    std::vector<std::string> getPermissions() const override {
        auto perms = PermissionDecorator::getPermissions();
        perms.push_back("ADMIN_ROLE");
        return perms;
    }
};

// Decorador Concreto 2 - Acesso Premium
class PremiumAccessDecorator : public PermissionDecorator {
public:
    PremiumAccessDecorator(std::unique_ptr<UserIdentity> identity) 
        : PermissionDecorator(std::move(identity)) {}

    bool canAccess(const std::string& resource) const override {
        if (resource == "PREMIUM_CONTENT" || resource == "SUPORTE_VIP") {
            return true;
        }
        return PermissionDecorator::canAccess(resource);
    }

    std::vector<std::string> getPermissions() const override {
        auto perms = PermissionDecorator::getPermissions();
        perms.push_back("PREMIUM_ACCESS");
        return perms;
    }
};