# Padrão Comportamental: Chain of Responsibility


## Sobre o padrão
O padrão de projeto comportamental _Chain of Responsibility_ permite que uma solicitação seja passada por uma corrente de _handlers_: manipuladores, objetos responsáveis por processar a solicitação. Os handlers são organizados como em uma lista encadeada, com cada um apontando para o seu subsequente. A ideia é que, ao receberem uma solicitação, os handlers possam escolher se vão processá-la ou se vão passá-la para seu próximo, que fará a mesma verificação. Em outros casos, os handlers podem também representar etapas de validação pelas quais a requisição precisa passar. Portanto, o padrão CoR se torna extremamente útil para casos em que o processamento de uma solicitação possui demasiadas etapas ou pode ocorrer com variações dentro da mesma sequência de passos.

## Exemplo: Preenchimento de tabela ARP (Address Resolution Protocol)
O exemplo escolhido para ilustrar a implementação do padrão foi um simulador de _Resolução ARP_, protocolo de Rede que mapeia as redes locais em cada dispositivo por meio da ligação de um endereço lógico (IP) com o endereço físico (MAC) de cada máquina na rede. Quando desejam realizar a comunicação, as máquinas seguem o seguinte passo a passo, no qual foi aplicado o padrão CoR:
    1. Verifica se o par IP-MAC do host de destino já está anotado na tabela ARP local (cache). Se estiver, a cadeia para;
    2. Verifica se existe um mapeamento manual e permanente configurado para aquele host. Se existir, a cadeira para;
    3. Se as etapas anteriores falharem, envia uma solicitação ARP em Broadcast na rede, perguntando quem tem o IP do destino para poder descobrir seu MAC.


### Estrutura do padrão no exemplo
![alt text](mermaid-diagram-2025-11-30-203659.png "Diagrama UML")
+ **Handler**: define a interface para os handlers concretos. Trata-se da classe _ARPHandler_, que define o contrato e a capacidade de vincular o próximo elo; 
+ **Handlers Concretos**: são os manipuladores específicos, as etapas de processamento do ARP: _ARPCacheHandler_, _StaticMappingHandler_ e _ARPBroadcastHandler_.
+ **Objeto**: é o próprio pacote da requisição que será passado à cadeia, sendo, nesse caso, a struct _ARPRequest_.


### Código do exemplo
O código de exemplo foi implementado em C++, com auxílio da ferramenta LLM _Gemini_. A divisão dos arquivos é a seguinte:
+ **ARPHandler.h**: possui a interface dos handlers;
+ **ARPHandlers.cpp**: implementa os diferentes tipos de handlers que serão utilizados na cadeia;
+ **ARPRequest.h**: possui a definição do objeto a ser passado para a cadeia e permite o armazenamento do resultado das operações;
+ **clientMain.cpp**: simula um Sistema Operacional que monta a cadeia e inicia o processo de resolução.


**Para testar o código:** 
+ Compilar: ` g++ clientMain.cpp ARPHandlers.cpp -o arp_resolver -std=c++17 `
+ Rodar executável: ` ./arp_resolver `


## Referências
Chain of Responsibility. Disponível em: <https://refactoring.guru/pt-br/design-patterns/chain-of-responsibility>.



‌