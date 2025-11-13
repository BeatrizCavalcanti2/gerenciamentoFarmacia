#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "farmaciaFuncoes.h" // Inclui todas as structs e defines

void gerarRelatorio() {
    FILE *fMed = fopen(ARQUIVO_MEDICAMENTOS, "rb");
    FILE *fVenda = fopen(ARQUIVO_VENDAS, "rb");
    FILE *fCliente = fopen(ARQUIVO_CLIENTES, "rb");
      
    printf("\n\n----------- RELATORIO GERAL DA FARMACIA ------------\n");
        
    // --- Relatorio de Estoque ---
    printf("\n------------- 1. Relatorio de Estoque --------------\n");
    if (!fMed) {
        printf("Arquivo de medicamentos nao encontrado.\n");
    } else {
        Medicamento med; // Usa a struct do .h
        while (fread(&med, sizeof(Medicamento), 1, fMed)) {
            if (med.ativo) {
                printf("ID: %d | Nome: %-20s | Qtd: %d | Preco: R$ %.2f\n", 
                       med.id, med.nomeMedicamento, med.quantidade, med.preco);
            }
        }
        fclose(fMed);
    }

    // --- Relatório de Vendas ---
    printf("\n-------------- 2. Relatorio de Vendas --------------\n");
    if (!fVenda) {
        printf("Arquivo de vendas nao encontrado.\n");
    } else {
        Venda vend; // Usa a struct do .h
        while (fread(&vend, sizeof(Venda), 1, fVenda)) {
            // CORRIGIDO: Usa os campos corretos da struct Venda
            printf("ID Venda: %d | Data: %s | ID Cliente: %d | ID Med: %d | Qtd: %d | Valor: R$ %.2f\n",
                   vend.idVenda, vend.data, vend.idCliente, vend.idMedicamento, 
                   vend.quantidadeVendida, vend.valorTotal);
        }
        fclose(fVenda);
    }
    
    // --- Relatório de Clientes ---
    printf("\n------------- 3. Relatorio de Clientes -------------\n");
    if (!fCliente) {
        printf("Arquivo de clientes nao encontrado.\n");
    } else {
        Cliente c; // Usa a struct do .h
        while (fread(&c, sizeof(Cliente), 1, fCliente)) {
            printf("ID: %d | Nome: %-20s | CPF: %s\n", c.id, c.nome, c.cpf);
        }
        fclose(fCliente);
    }
    
    printf("\n------------------ Fim do Relatorio ----------------\n");
}