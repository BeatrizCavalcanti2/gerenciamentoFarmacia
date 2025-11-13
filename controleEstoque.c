#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "farmaciaFuncoes.h"

//Função para pegar o próximo ID
int obterProximoIdMedicamento() {
    FILE *arquivo = fopen(ARQUIVO_MEDICAMENTOS, "rb");
    if (arquivo == NULL) {
        return 1;
    }
    Medicamento temp;
    int ultimoId = 0;
    while (fread(&temp, sizeof(Medicamento), 1, arquivo)) {
        if (temp.id > ultimoId) {
            ultimoId = temp.id;
        }
    }
    fclose(arquivo);
    return ultimoId + 1;
}

//Cadastro do medicamento
void cadastrarMedicamento() {
    Medicamento med;
    FILE *arquivo = fopen(ARQUIVO_MEDICAMENTOS, "ab");

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }

    printf("\n-------------- CADASTRO DE MEDICAMENTO -------------\n");
    med.id = obterProximoIdMedicamento();
    printf("ID gerado: %d\n", med.id);
    
    printf("Nome do medicamento: ");
    scanf(" %[^\n]", med.nomeMedicamento);

    printf("Preco: ");
    scanf("%f", &med.preco);
    
    printf("Quantidade: ");
    scanf("%d", &med.quantidade);
   
    med.ativo = 1;

    fwrite(&med, sizeof(Medicamento), 1, arquivo);
    fclose(arquivo);
    printf("Medicamento cadastrado com sucesso!\n");
}

//Lista medicamentos
void listarMedicamentos() {
    Medicamento med;
    FILE *arquivo = fopen(ARQUIVO_MEDICAMENTOS, "rb");

    if (arquivo == NULL) {
        printf("Nenhum medicamento cadastrado ainda.\n");
        return;
    }

    printf("\n-------------- LISTA DE MEDICAMENTOS ---------------\n");
    while (fread(&med, sizeof(Medicamento), 1, arquivo)) {
        if (med.ativo == 1) { //Só mostra medicamentos ativos
            printf("ID: %d\n", med.id);
            printf("Nome: %s\n", med.nomeMedicamento);
            printf("Preco: R$ %.2f\n", med.preco);
            printf("Quantidade: %d\n", med.quantidade);
            printf("----------------------------------------------------\n");
        }
    }
    fclose(arquivo);
}

//Atualiza a quantidade
void atualizarQuantidade() {
    int id, novaQtd, encontrado = 0;
    Medicamento med;
    FILE *arquivo = fopen(ARQUIVO_MEDICAMENTOS, "rb+"); 

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }

    printf("\nDigite o ID do medicamento a atualizar: ");
    scanf("%d", &id);

    while (fread(&med, sizeof(Medicamento), 1, arquivo)) {
        if (med.id == id && med.ativo == 1) {
            printf("Medicamento: %s\n", med.nomeMedicamento);
            printf("Quantidade atual: %d\n", med.quantidade);
            printf("Nova quantidade: ");
            scanf("%d", &novaQtd);
            med.quantidade = novaQtd;

            //Volta o cursor para a posição correta e reescreve o registro
            fseek(arquivo, -sizeof(Medicamento), SEEK_CUR);
            fwrite(&med, sizeof(Medicamento), 1, arquivo);
            
            printf("Quantidade atualizada com sucesso!\n");
            encontrado = 1;
            break;
        }
    }

    if (!encontrado)
        printf("Medicamento nao encontrado ou inativo.\n");

    fclose(arquivo);
}

//Remove o medicamento 
void excluirMedicamento() {
    int id, encontrado = 0;
    Medicamento med;
    FILE *arquivo = fopen(ARQUIVO_MEDICAMENTOS, "rb+");

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }

    printf("\nDigite o ID do medicamento a remover: ");
    scanf("%d", &id);

    while (fread(&med, sizeof(Medicamento), 1, arquivo)) {
        if (med.id == id && med.ativo == 1) {
            med.ativo = 0;
            
            fseek(arquivo, -sizeof(Medicamento), SEEK_CUR);
            fwrite(&med, sizeof(Medicamento), 1, arquivo);
            
            printf("Medicamento removido com sucesso!\n");
            encontrado = 1;
            break;
        }
    }

    if (!encontrado)
        printf("Medicamento nao encontrado.\n");

    fclose(arquivo);
}


//Menu de controle de estoque
void controleEstoque() {
    int opcao;
    do {
        printf("\n---------------- CONTROLE DE ESTOQUE ---------------\n");
        printf("1. Cadastrar medicamento\n");
        printf("2. Listar medicamentos\n");
        printf("3. Atualizar quantidade\n");
        printf("4. Remover medicamento\n");
        printf("5. Voltar ao menu principal\n");
        printf("----------------------------------------------------\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar(); //Limpa o enter

        switch (opcao) {
            case 1: 
	            cadastrarMedicamento(); 
	            break;
            case 2: 
	            listarMedicamentos(); 
	            break;
            case 3: 
	            atualizarQuantidade(); 
	            break;
            case 4: 
	            excluirMedicamento(); 
	            break;
            case 5: 
	            printf("Voltando ao menu principal...\n"); 
	            break;
            default: 
	            printf("Opcao invalida!\n");
        }
    } while (opcao != 5);
}