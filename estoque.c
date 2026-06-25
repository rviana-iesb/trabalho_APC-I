#include <stdio.h>
#include <string.h>

#define MAX_PRODUTOS 10

/* DEFINIÇÃO DAS TRÊS STRUCTS PERSONALIZADAS */

// Struct 1: Informações do fornecedor
struct Fornecedor {
    int id;
    char nome[50];
    char telefone[20];
};

// Struct 2: Classificação e agrupamento de produtos
struct Categoria {
    int id;
    char nome[50];
    char descricao[100];
};

// Struct 3: Entidade
struct Produto {
    int id;
    char nome[50];
    float preco;
    int qtd;
    struct Fornecedor fornecedor;
    struct Categoria categoria;
};

int main() {
    // Vetor max registros
    struct Produto estoque[MAX_PRODUTOS];
    
    // Controle register amount preenchidos
    int qtd_atual = 0;
    int opcao = -1;

    //auxiliar 
    int i, j, id_busca, id_existe, encontrado;
    int temp_id;
    float temp_preco;
    int temp_qtd;

    // Main laço repetição 
    do {
        printf("\n==================================================\n");
        printf("                GESTAO DE ESTOQUE                 \n");
        printf("==================================================\n");
        printf("1. Cadastrar Produto\n");
        printf("2. Listar Produtos\n");
        printf("3. Buscar Produto por ID\n");
        printf("4. Atualizar Produto\n");
        printf("5. Remover Produto\n");
        printf("0. Sair do Sistema\n");
        printf("==================================================\n");
        printf("Escolha uma opcao: ");
        
        // Validação input
        if (scanf("%d", &opcao) != 1) {
            printf("\n--------------------------------------------------\n");
            printf("ERRO: Entrada invalida. Digite apenas numeros.\n");
            printf("--------------------------------------------------\n");
            while (getchar() != '\n'); // Clean buffer
            continue;
        }

        switch (opcao) {
            case 1: // CADASTRAR / CREATE
                if (qtd_atual >= MAX_PRODUTOS) {
                    printf("\n--------------------------------------------------\n");
                    printf("ERRO: Limite de posicoes do estoque atingido (%d).\n", MAX_PRODUTOS);
                    printf("--------------------------------------------------\n");
                    break;
                }

                printf("\n--- CADASTRAR NOVO PRODUTO ---\n");
                printf("Digite o ID unico do produto: ");
                if (scanf("%d", &temp_id) != 1) {
                    printf("ERRO: ID invalido.\n");
                    while (getchar() != '\n');
                    break;
                }

                // Check identificador unico 
                id_existe = 0;
                for (i = 0; i < qtd_atual; i++) {
                    if (estoque[i].id == temp_id) {
                        id_existe = 1;
                        break;
                    }
                }

                if (id_existe) {
                    printf("\n--------------------------------------------------\n");
                    printf("ERRO: Ja existe um produto cadastrado com o ID %d.\n", temp_id);
                    printf("--------------------------------------------------\n");
                    break;
                }

                estoque[qtd_atual].id = temp_id;

                printf("Nome do produto: ");
                scanf(" %[^\n]", estoque[qtd_atual].nome);

                // Conferindo os valores
                printf("Preco do produto: ");
                if (scanf("%f", &temp_preco) != 1 || temp_preco < 0) {
                    printf("ERRO: Valor de preco invalido.\n");
                    while (getchar() != '\n');
                    break;
                }
                estoque[qtd_atual].preco = temp_preco;

                // Conferindo os valores
                printf("Quantidade inicial em estoque: ");
                if (scanf("%d", &temp_qtd) != 1 || temp_qtd < 0) {
                    printf("ERRO: Quantidade invalida.\n");
                    while (getchar() != '\n');
                    break;
                }
                estoque[qtd_atual].qtd = temp_qtd;

                // Struct Fornecedor
                printf("\n--- Dados do Fornecedor ---\n");
                printf("ID do Fornecedor: ");
                scanf("%d", &estoque[qtd_atual].fornecedor.id);
                printf("Nome da Empresa: ");
                scanf(" %[^\n]", estoque[qtd_atual].fornecedor.nome);
                printf("Telefone de Contato: ");
                scanf(" %[^\n]", estoque[qtd_atual].fornecedor.telefone);

                // Struct Categoria
                printf("\n--- Dados da Categoria ---\n");
                printf("ID da Categoria: ");
                scanf("%d", &estoque[qtd_atual].categoria.id);
                printf("Nome da Categoria: ");
                scanf(" %[^\n]", estoque[qtd_atual].categoria.nome);
                printf("Descricao Breve: ");
                scanf(" %[^\n]", estoque[qtd_atual].categoria.descricao);

                qtd_atual++;
                printf("\n--------------------------------------------------\n");
                printf("SUCESSO: Produto cadastrado com exito!\n");
                printf("--------------------------------------------------\n");
                break;

            case 2: // LISTAR / READ ALL
                if (qtd_atual == 0) {
                    printf("\n--------------------------------------------------\n");
                    printf("AVISO: Operacao invalida. Naum tem registros cadastrados.\n");
                    printf("--------------------------------------------------\n");
                    break;
                }

                // Apresentação da Tabela
                printf("\n--------------------------------------------------------------------------------------------------------\n");
                printf("ID   | NOME DO PRODUTO      | PRECO     | QTD | CATEGORIA       | FORNECEDOR\n");
                printf("--------------------------------------------------------------------------------------------------------\n");
                for (i = 0; i < qtd_atual; i++) {
                    printf("%-4d | %-20s | R$%-7.2f | %-3d | %-15s | %-15s\n",
                           estoque[i].id,
                           estoque[i].nome,
                           estoque[i].preco,
                           estoque[i].qtd,
                           estoque[i].categoria.nome,
                           estoque[i].fornecedor.nome);
                }
                printf("--------------------------------------------------------------------------------------------------------\n");
                printf("Total de registros ativos: %d de %d vagas.\n", qtd_atual, MAX_PRODUTOS);
                break;

            case 3: // BUSCAR POR IDENTIFICADOR / READ ONE
                if (qtd_atual == 0) {
                    printf("\n--------------------------------------------------\n");
                    printf("AVISO: Operacao invalida. Naum tem registros para buscar.\n");
                    printf("--------------------------------------------------\n");
                    break;
                }

                printf("\nDigite o ID do produto que deseja pesquisar: ");
                scanf("%d", &id_busca);

                // Varredura linear ID
                encontrado = -1;
                for (i = 0; i < qtd_atual; i++) {
                    if (estoque[i].id == id_busca) {
                        encontrado = i;
                        break;
                    }
                }

                if (encontrado == -1) {
                    printf("\n--------------------------------------------------\n");
                    printf("ERRO: Produto com o ID %d naum foi localizado.\n", id_busca);
                    printf("--------------------------------------------------\n");
                } else {
                    // Exibição detalhada de todas as informações internas agrupadas pelas structs
                    printf("\n==================================================\n");
                    printf("               PRODUTO ENCONTRADO                 \n");
                    printf("==================================================\n");
                    printf("ID Produto: %d\n", estoque[encontrado].id);
                    printf("Nome:       %s\n", estoque[encontrado].nome);
                    printf("Preco:      R$ %.2f\n", estoque[encontrado].preco);
                    printf("Estoque:    %d unidades\n", estoque[encontrado].qtd);
                    printf("--------------------------------------------------\n");
                    printf("Categoria:  [%d] %s\n", estoque[encontrado].categoria.id, estoque[encontrado].categoria.nome);
                    printf("Descricao:  %s\n", estoque[encontrado].categoria.descricao);
                    printf("--------------------------------------------------\n");
                    printf("Fornecedor: [%d] %s\n", estoque[encontrado].fornecedor.id, estoque[encontrado].fornecedor.nome);
                    printf("Contato:    %s\n", estoque[encontrado].fornecedor.telefone);
                    printf("==================================================\n");
                }
                break;

            case 4: // UPDATE
                if (qtd_atual == 0) {
                    printf("\n--------------------------------------------------\n");
                    printf("AVISO: Operacao invalida. Naum tem registros para atualizar.\n");
                    printf("--------------------------------------------------\n");
                    break;
                }

                printf("\nDigite o ID do produto que deseja atualizar: ");
                scanf("%d", &id_busca);

                encontrado = -1;
                for (i = 0; i < qtd_atual; i++) {
                    if (estoque[i].id == id_busca) {
                        encontrado = i;
                        break;
                    }
                }

                if (encontrado == -1) {
                    printf("\n--------------------------------------------------\n");
                    printf("ERRO: Produto com ID %d naum encontrado.\n", id_busca);
                    printf("--------------------------------------------------\n");
                } else {
                    printf("\n--- REESCREVENDO DADOS DO PRODUTO (ID %d) ---\n", estoque[encontrado].id);
                    
                    printf("Novo nome do produto: ");
                    scanf(" %[^\n]", estoque[encontrado].nome);

                    printf("Novo preco: ");
                    if (scanf("%f", &temp_preco) != 1 || temp_preco < 0) {
                        printf("ERRO: Preco invalido. Alteracao cancelada.\n");
                        while (getchar() != '\n');
                        break;
                    }
                    estoque[encontrado].preco = temp_preco;

                    printf("Nova quantidade em estoque: ");
                    if (scanf("%d", &temp_qtd) != 1 || temp_qtd < 0) {
                        printf("ERRO: Quantidade invalida. Altercao cancelada.\n");
                        while (getchar() != '\n');
                        break;
                    }
                    estoque[encontrado].qtd = temp_qtd;

                    // Atualizando sub-estruturas
                    printf("\n--- Novos Dados do Fornecedor ---\n");
                    printf("ID do Fornecedor: ");
                    scanf("%d", &estoque[encontrado].fornecedor.id);
                    printf("Nome da Empresa: ");
                    scanf(" %[^\n]", estoque[encontrado].fornecedor.nome);
                    printf("Telefone: ");
                    scanf(" %[^\n]", estoque[encontrado].fornecedor.telefone);

                    printf("\n--- Novos Dados da Categoria ---\n");
                    printf("ID da Categoria: ");
                    scanf("%d", &estoque[encontrado].categoria.id);
                    printf("Nome da Categoria: ");
                    scanf(" %[^\n]", estoque[encontrado].categoria.nome);
                    printf("Descricao: ");
                    scanf(" %[^\n]", estoque[encontrado].categoria.descricao);

                    printf("\n--------------------------------------------------\n");
                    printf("SUCESSO: Registro modificado com sucesso!\n");
                    printf("--------------------------------------------------\n");
                }
                break;

            case 5: // DELETE
                if (qtd_atual == 0) {
                    printf("\n--------------------------------------------------\n");
                    printf("AVISO: Operacao invalida. Naum tem registros para remover.\n");
                    printf("--------------------------------------------------\n");
                    break;
                }

                printf("\nDigite o ID do produto que deseja remover: ");
                scanf("%d", &id_busca);

                encontrado = -1;
                for (i = 0; i < qtd_atual; i++) {
                    if (estoque[i].id == id_busca) {
                        encontrado = i;
                        break;
                    }
                }

                if (encontrado == -1) {
                    printf("\n--------------------------------------------------\n");
                    printf("ERRO: Produto com ID %d naum foi encontrado.\n", id_busca);
                    printf("--------------------------------------------------\n");
                } else {
                    // Reorganizar
                    for (j = encontrado; j < qtd_atual - 1; j++) {
                        estoque[j] = estoque[j + 1];
                    }
                    
                    qtd_atual--;
                    printf("\n--------------------------------------------------\n");
                    printf("SUCESSO: Produto removido do sistema de estoque!\n");
                    printf("--------------------------------------------------\n");
                }
                break;

            case 0:
                printf("\n==================================================\n");
                printf("       SISTEMA ENCERRADO. BYE!          \n");
                printf("==================================================\n");
                break;

            default:
                printf("\n--------------------------------------------------\n");
                printf("ERRO: Opcao invalida. Selecione um item do menu.\n");
                printf("--------------------------------------------------\n");
                break;
        }
    } while (opcao != 0);

    return 0;
}