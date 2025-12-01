# Padrão Estrutural: Decorator


## Sobre o padrão
O padrão de projeto estrutural _Decorator_ permite anexar novas responsabilidades a um objeto existente dinamicamente, sem modificar sua classe. É uma alternativa flexível à herança (subclassing) para estender funcionalidades, utilizando o princípio da Composição no lugar de Herança. Este padrão funciona envolvendo o objeto original, chamado de Componente, em um objeto _wrapper_, o Decorador em si, que compartilha a mesma interface do Componente. Isso permite o encadeamento ou aninhamento de múltiplos decoradores para adicionar comportamentos em camadas, tudo isso em tempo de execução, o que evita o problema de explosão de subclasses.


## Exemplo: Gerenciamento de Permissões e Níveis de Acesso
O exemplo escolhido para ilustrar a implementação do padrão foi um simulador de _Gerenciamento de Permissões e Níveis de Acesso_ para usuários em um sistema. O objetivo é permitir que um usuário base (BasicUser) receba novas permissões (AdminRole, PremiumAccess) em tempo de execução sem que a classe original do usuário precise ser modificada.
O sistema utiliza o Decorator para envolver um objeto de usuário base, adicionando a ele a responsabilidade de autorização para recursos específicos. A lógica de permissão é delegada e verificada sequencialmente, mantendo a classe base focada apenas em suas funcionalidades essenciais.


### Estrutura do padrão no exemplo
![alt text](mermaid-diagram-2025-11-30-231112.png "Diagrama UML")
+ **Componente**: define a interface comum para o componente e os decoradores. Trata-se da classe abstrata _UserIdentity_, que define os contratos de acesso e identificação;
+ **Componente Concreto**: é a implementação fundamental, a classe _BasicUser_, que define o comportamento padrão;
+ **Decorador Base**: define a interface do Decorador e mantém uma referência ao objeto encapsulado. É a classe abstrata _PermissionDecorator_;
+ **Decoradores Concretos**: são os manipuladores específicos que adicionam funcionalidades. São as classes _AdminRoleDecorator_ e _PremiumAccessDecorator_, que estendem o método canAccess com suas regras específicas antes ou depois de delegar a chamada.


### Código do exemplo
O código de exemplo foi implementado em C++, com auxílio da ferramenta LLM _Gemini_. A divisão dos arquivos está descrita a seguir:
+ **UserIdentity.h**: possui a interface do Componente e a definição do Componente Concreto;
+ **PermissionDecorators.h**: implementa a interface do Decorador Base e as classes de Decoradores Concretos;
+ **clientMain.cpp**: simula o código cliente que monta as decorações aninhadas e testa as permissões concedidas. 


**Para testar o código:** 
+ Compilar: ` g++ clientMain.cpp -o access_decorator -std=c++17 `
+ Rodar executável: ` ./access_decorator `


## Referências
Decorator. Disponível em: <https://refactoring.guru/pt-br/design-patterns/decorator>.



‌