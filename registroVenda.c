#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "farmaciaFuncoes.h"

//Função para pegar o próximo id
int obterProximoIdVenda() {
    FILE *arquivo = fopen(ARQUIVO_VENDAS, "rb");
    if (arquivo == NULL) {
        return 1;
    }
    Venda temp;
    int ultimoId = 0;
    while (fread(&temp, sizeof(Venda), 1, arquivo)) {
        if (temp.idVenda > ultimoId) {
            ultimoId = temp.idVenda;
        }
    }
    fclose(arquivo);
    return ultimoId + 1;
}

//Função para atualizar o Estoque
void atualizarEstoqueAposVenda(int idMedicamento, int qtdVendida) {
    Medicamento med;
    FILE *arquivo = fopen(ARQUIVO_MEDICAMENTOS, "rb+");
    if (arquivo == NULL) return;

    while (fread(&med, sizeof(Medicamento), 1, arquivo)) {
        if (med.id == idMedicamento && med.ativo == 1) {
            med.quantidade -= qtdVendida; 
            fseek(arquivo, -sizeof(Medicamento), SEEK_CUR);
            fwrite(&med, sizeof(Medicamento), 1, arquivo);
            break;
        }
    }
    fclose(arquivo);
}

//Função do registro de venda
void registroVenda() {
    printf("\n--------------- Clientes Cadastrados ---------------\n");
    FILE *fClientes = fopen(ARQUIVO_CLIENTES, "rb");
    if(fClientes) {
        Cliente c;
        while(fread(&c, sizeof(Cliente), 1, fClientes)){
            printf("ID: %d | Nome: %s | CPF: %s\n", c.id, c.nome, c.cpf);
        }
        fclose(fClientes);
    } else {
        printf("Nenhum cliente cadastrado.\n");
        return;
    }
    printf("\n------------- Medicamentos Disponiveis -------------\n");
    listarMedicamentos(); 

    Venda novaVenda;
    Cliente clienteVenda;
    Medicamento medVenda;
    int clienteEncontrado = 0, medicamentoEncontrado = 0;
    printf("\n---------------- Registro de Venda -----------------\n");
    printf("Digite o ID do cliente: ");
    scanf("%d", &novaVenda.idCliente);
    fClientes = fopen(ARQUIVO_CLIENTES, "rb");
    if(fClientes){
        while(fread(&clienteVenda, sizeof(Cliente), 1, fClientes)){
            if(clienteVenda.id == novaVenda.idCliente){
                clienteEncontrado = 1;
                break;
            }
        }
        fclose(fClientes);
    }
    if (!clienteEncontrado) {
        printf("Cliente não encontrado :/\n");
        return;
    }

    printf("Digite o ID do medicamento: ");
    scanf("%d", &novaVenda.idMedicamento);

    FILE *fMed = fopen(ARQUIVO_MEDICAMENTOS, "rb");
     if(fMed){
        while(fread(&medVenda, sizeof(Medicamento), 1, fMed)){
            if(medVenda.id == novaVenda.idMedicamento && medVenda.ativo == 1){
                medicamentoEncontrado = 1;
                break;
            }
        }
        fclose(fMed);
    }
    if (!medicamentoEncontrado) {
        printf("Medicamento não encontrado ou inativo.\n");
        return;
    }

    printf("Digite a quantidade vendida: ");
    scanf("%d", &novaVenda.quantidadeVendida);

    if (novaVenda.quantidadeVendida > medVenda.quantidade) {
        printf("Estoque insuficiente. Estoque atual: %d\n", medVenda.quantidade);
        return;
    }

    //Cálculo do valor total
    novaVenda.valorTotal = medVenda.preco * novaVenda.quantidadeVendida;

    printf("Digite a data da venda (DD/MM/AAAA): ");
    scanf("%10s", novaVenda.data);
    novaVenda.idVenda = obterProximoIdVenda();

    //Salva a venda no arquivo
    FILE *fileVendas = fopen(ARQUIVO_VENDAS, "ab");
    if (fileVendas) {
        fwrite(&novaVenda, sizeof(Venda), 1, fileVendas);
        fclose(fileVendas);
    } else {
        printf("Erro ao salvar a venda!\n");
        return;
    }

    //Atualiza o estoque depois da venda
    atualizarEstoqueAposVenda(novaVenda.idMedicamento, novaVenda.quantidadeVendida);

    printf("Venda registrada com sucesso! ID Venda: %d | Total: R$ %.2f\n", novaVenda.idVenda, novaVenda.valorTotal);
}