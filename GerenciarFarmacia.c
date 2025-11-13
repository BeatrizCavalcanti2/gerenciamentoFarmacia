#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "farmaciaFuncoes.h" 


int MenuPrincipal() {
    int opcao;
    printf("----------------------------------------------------\n");
	printf("Menu Principal da Farmacia\n");
	printf("----------------------------------------------------\n");
    printf("Escolha uma opcao para ir para: \n");
	printf("1. Tela de controle de estoque de medicamento\n");
	printf("2. Tela de registro de vendas\n");
	printf("3. Tela de cadastro de cliente\n");
	printf("4. Tela de geracao de relatorio\n");
	printf("5. Sair do Programa :) \n");
	printf("----------------------------------------------------\n");
    printf("Escolha uma opcao: ");
    scanf("%d", &opcao);
    printf("----------------------------------------------------\n");
    getchar(); //Limpa o enter
    return opcao;
}

int main() {
    int opcao;

    while (1) { //Menu Principal - Chamada das funções
        opcao = MenuPrincipal();
        switch (opcao) {
            case 1:
		            controleEstoque(); 
		            break;
            case 2: 
		            registroVenda(); 
		            break;
            case 3: 
		            cadastroCliente(); 
		            break; 
            case 4: 
		            gerarRelatorio(); 
		            break;
            case 5:
                printf("Saindo...\n");
                exit(0);
            default:
                printf("Opcao invalida!\n");
        }
    }
    return 0;
}