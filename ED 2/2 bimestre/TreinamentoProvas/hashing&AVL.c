#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <TADarvore.h>


typedef arvore Tree;
//Construcao da estrutura dinamica e geracao do relatorio atraves das estruturas: Lista ordenada pelo codigo do cargo (codCargo, raiz da arvore AVL, prox ->)

//A arvore AVL vai ter como valor a posicao do arquivo de funcionarios com aquele codigo de cargo

// Arquivo de funcionarios Mat, nome, sexo, codcargo, status
// Arquivo de cargos (hashing) Codcargo, nome, salario base, categoriaIR, elo
// Arquivo IRRF (ordenado) CategoriaIR, Aliquota

//Relatorio deve seguir essa ordem - Cod, nome, cargo, salarioBase, Aliquota, IRRF, Salario liquido

//Estrutura de dados
struct regfunc
{
    int matricula, codcargo;
    char sexo, nome[50], status[6];
};typedef struct regfunc Regfunc;

struct regcargo
{
    int codcargo, categoriaIR, elo;
    float salarioBase;
    char nome[50];
};typedef struct regcargo Regcargo;

struct regirrf
{
    int categoriaIR;
    float aliquota;
};typedef struct regirrf RegIRRF;

//Struct da lista dinamica

struct listaor
{
    int codcargo;
    Tree *raiz;
    struct listaor *prox;
};typedef struct listaor Listaor;


int main(void)
{

    return 0;
}