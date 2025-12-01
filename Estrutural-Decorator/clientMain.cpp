#include "PermissionDecorators.h"
#include <iostream>

void testAccess(const UserIdentity& user, const std::string& resource) {
    std::cout << "  -> Acessando '" << resource << "': " 
              << (user.canAccess(resource) ? " PERMITIDO" : " NEGADO") << std::endl;
}

void showPermissions(const UserIdentity& user) {
    auto perms = user.getPermissions();
    std::cout << "  Permissões Ativas: ";
    for (const auto& p : perms) {
        std::cout << "[" << p << "] ";
    }
    std::cout << std::endl;
}

int main() {
    std::cout << "### PADRAO DECORATOR: Gerenciamento de Permissoes ###\n" << std::endl;

    // 1. USUÁRIO BÁSICO 
    std::unique_ptr<UserIdentity> basicUser = std::make_unique<BasicUser>("UsuarioConvidado");
    std::cout << "USUARIO: " << basicUser->getUsername() << std::endl;
    showPermissions(*basicUser);
    testAccess(*basicUser, "PUBLIC");
    testAccess(*basicUser, "ADMIN_PANEL"); 
    testAccess(*basicUser, "PREMIUM_CONTENT");

    std::cout << "\n------------------------------------------------------" << std::endl;

    // 2. USUÁRIO PREMIUM
    std::unique_ptr<UserIdentity> premiumUser = 
        std::make_unique<PremiumAccessDecorator>(std::make_unique<BasicUser>("User123Premium"));
    
    std::cout << "USUARIO: " << premiumUser->getUsername() << std::endl;
    showPermissions(*premiumUser);
    testAccess(*premiumUser, "PUBLIC");
    testAccess(*premiumUser, "PREMIUM_CONTENT"); 
    testAccess(*premiumUser, "DELETE_RECORDS"); 

    std::cout << "\n------------------------------------------------------" << std::endl;

    // 3. ADMINISTRADOR PREMIUM (Decoração Múltipla/Aninhada)
    std::unique_ptr<UserIdentity> superUser = 
        std::make_unique<AdminRoleDecorator>(
            std::make_unique<PremiumAccessDecorator>(
                std::make_unique<BasicUser>("SuperDev")
            )
        );
        
    std::cout << "USUARIO: " << superUser->getUsername() << " (Admin + Premium)" << std::endl;
    showPermissions(*superUser);
    testAccess(*superUser, "ADMIN_PANEL");     // Concedido pelo AdminRoleDecorator
    testAccess(*superUser, "PREMIUM_CONTENT"); // Concedido pelo PremiumAccessDecorator
    testAccess(*superUser, "PUBLIC");          // Concedido pelo BasicUser
    
    return 0;
}