#Padrão Criacional: Factory Method

##Sobre o padrão
O padrão de projeto criacional _Factory Method_ permite o encapsulamento do código criador de objetos, fornecendo uma interface para criar objetos parecidos sem que seja necessário especificar sua classe concreta. Na prática, ele é útil quando desejamos criar classes parecidas e que possuem métodos com a mesma finalidade, mas que funcionam de maneira diferente, algo que não precisa ser notado pelo cliente da aplicação. A principal vantagem deste padrão é que resolve problemas relacionados ao alto acoplamento.

##Exemplo: Gerenciador de Conexão com Banco de Dados
