#include <stdio.h>
#include <string.h>
#include "farmaciaFuncoes.h" 

//Função para pegar o próximo id
int obterProximoIdCliente() {
    FILE *arquivo = fopen(ARQUIVO_CLIENTES, "rb");
    if (arquivo == NULL) {
        return 1; //Se o arquivo estiver nulo  o primeiro id ainda será 1
    }
    
    Cliente temp;
    int ultimoId = 0;
    while (fread(&temp, sizeof(Cliente), 1, arquivo)) {
        if (temp.id > ultimoId) {
            ultimoId = temp.id;
        }
    }
    fclose(arquivo);
    return ultimoId + 1;
}

void cadastroCliente() { 
    Cliente clientes; //Usa a struct definida na biblioteca "farmaciaFuncoes.h"
    int opcao;
    FILE *arquivo;

    do {
        clientes.id = obterProximoIdCliente();
        printf("\n--------------- Novo Cliente, ID: %d ---------------\n", clientes.id);
        
        printf("Nome Completo: ");
        scanf(" %[^\n]", clientes.nome);

        printf("CPF: ");
        scanf("%14s", clientes.cpf); 

        printf("Data de Nascimento (DD/MM/AAAA): ");
        scanf("%10s", clientes.datanasc);

        printf("CEP: ");
        scanf("%d", &clientes.cep);

        printf("Rua: ");
        scanf(" %[^\n]", clientes.rua);

        printf("Numero: ");
        scanf("%d", &clientes.numeroRua);

        printf("Bairro: ");
        scanf(" %[^\n]", clientes.bairro);

        arquivo = fopen(ARQUIVO_CLIENTES, "ab");

        if (arquivo == NULL) {
            printf("Erro ao abrir o arquivo!\n");
            return; 
        }
        
        fwrite(&clientes, sizeof(Cliente), 1, arquivo);
        fclose(arquivo);

        printf("\nCliente Cadastrado com Sucesso!\n");
        printf("Cadastrar novo Cliente? 1-SIM 2-NAO\n");
        scanf("%d", &opcao);

    } while (opcao == 1);

    printf("\nVoltando ao menu...");
}