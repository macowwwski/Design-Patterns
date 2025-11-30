# Padrão Criacional: Factory Method


## Sobre o padrão
O padrão de projeto criacional _Factory Method_ permite o encapsulamento do código criador de objetos, fornecendo uma interface para criar objetos parecidos sem que seja necessário especificar suas classes concretas. Na prática, ele é útil quando desejamos criar classes parecidas e que possuem métodos com a mesma finalidade, mas que funcionam de maneira diferente, algo que não precisa ser notado pelo cliente da aplicação. A principal vantagem deste padrão é que resolve problemas relacionados ao alto acoplamento, tornando o código flexível e escalável.


## Exemplo: Gerenciador de Conexão com Banco de Dados
Para ilustrar o uso do padrão, optou-se por implementar um "Gerenciador de Conexão com SGBD" fictício na linguagem C++. Nesse cenário, imaginamos um software que precisa interagir com diferentes tecnologias de Banco de Dados, mantendo, porém, a mesma lógica de negócios para todas as conexões. O padrão Factory Method foi aplicado aqui para padronizar a criação das conexões, simultaneamente permitindo que o comportamento da conexão fosse personalizado para cada SGBD distinto, como por exemplo o MySQL e o PostgreSQL.


### Estrutura do padrão no exemplo
![alt text](mermaid-diagram-2025-11-30-145010.png "Diagrama UML")
+ **Produto**: declara a interface comum a todos os objetos. Nesse caso, é representado pelo _DatabaseConnection_, que estabelece o "formato" do objeto conexão;
+ **Produtos Concretos**: são implementações que modificam a interface de produto para suas conexões específicas, no caso,  _MySQLConnection_ e _PostgreSQLConnection_;
+ **Criador**: declara o método fábrica, que devolve objetos do tipo produto. No exemplo, é o _ConnectionFactory_, que declara o método fábrica _createConnection()_;
+ **Criadores Concretos**: sobrescrevem o método fábrica base para criar produtos específicos. No exemplo, são o _DevServerFactory_ e o _ProductionServerFactory_, que estão retornando _MySQLConnection_ e _PostgreSQLConnection_, respectivamente. 


### Código do exemplo
O código de exemplo foi implementado em C++, com auxílio da ferramenta LLM _Gemini_. A divisão dos arquivos leva em conta a divisão de classes explicada no tópico anterior. O conteúdo de cada arquivo está expresso a seguir:
+ **databaseConnection.h**: define a interface do Produto e dos Produtos Concretos;
+ **databaseConnection.cpp**: implementação do Produto e dos Produtos Concretos;
+ **connectionFactory.h**: define as interfaces da fábrica de conexões, o Criador e Criadores Concretos;
+ **connectionFactory.cpp**: implementação do método fábrica para Produtos Concretos;
+ **clientMain.cpp**: simula a aplicação cliente, com chamada aos métodos de criação de conexões.


**Para testar o código:** 
+ Compilar: `g++ databaseConnection.cpp connectionFactory.cpp clientMain.cpp -o factory_test -std=c++14 `
+ Rodar executável: ` ./factory_test `


## Referências
Factory Method. Disponível em: <https://refactoring.guru/pt-br/design-patterns/factory-method>.


‌Factory Method em C++ / Padrões de Projeto. Disponível em: <https://refactoring.guru/pt-br/design-patterns/factory-method/cpp/example>. 

‌