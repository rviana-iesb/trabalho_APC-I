    Sistema de Controle de Estoque
Este projeto foi construído para consolidar os fundamentos da linguagem C ensinados ao longo das aulas práticas. Ele consiste em uma aplicação de terminal para gerenciar o inventário de uma empresa.
    
    Especificações Técnicas
Implementa 3 structs de dados:
  1. `Fornecedor` (ID, Nome Comercial, Telefone)
  2. `Categoria` (ID, Nome do Segmento, Descrição)
  3. `Produto` (ID Único, Nome, Preço, Quantidade) + Inclusão das structs anteriores.

Os registros ficam salvos em um vetor estático dimensionado para até 10 elementos simultâneos. A exclusão de itens faz o rearranjo manual das posições na memória.

Bloqueio contra input de IDs duplicados, filtragem contra valores negativos e tratamento de entradas incorretas

Você conseguira rodar o programa de duas maneiras

--Metodo1-- (Necessita compiler like GCC)
1. `Compile o programa`
    gcc estoque.c -o estoque

2. `Rode o Programa`
    cd /localdoarquivo (C:\Users\Rafael\Documents)
    ./estoque

--Metodo2-- (Recomendado)
1. `Baixe o Executavel`
    estoque.exe

2. `Rode o Programa`
    cd /localdoarquivo (C:\Users\Rafael\Documents)
    ./estoque