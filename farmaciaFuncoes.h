#ifndef FARMACIA_FUNCOES_H
#define FARMACIA_FUNCOES_H
#define ARQUIVO_MEDICAMENTOS "farmacia.bin" 
#define ARQUIVO_CLIENTES "clientes.bin"
#define ARQUIVO_VENDAS "vendas.bin"

//Structs das Entidades
typedef struct {
    int id;
    char nomeMedicamento[50];
    float preco;
    int quantidade;
    int ativo; //Se for 1 está Ativo e 0 Removido
} Medicamento;

typedef struct {
    int id; 
    char nome[100];
    char cpf[15];
    char datanasc[11];
    char rua[30];
    char bairro[30];
    int numeroRua;
    int cep;
} Cliente;

typedef struct {
    int idVenda;
    int idCliente;
    int idMedicamento;
    int quantidadeVendida;
    float valorTotal;
    char data[11]; 
} Venda;


//Declaração das funções
int MenuPrincipal();

// Funções de estoque
void controleEstoque();
void cadastrarMedicamento();
void listarMedicamentos();
void atualizarQuantidade();
void excluirMedicamento();

//Funções de cliente
void cadastroCliente(); 

//Vendas e relatório
void registroVenda();
void gerarRelatorio();

#endif