#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <TADarvore.h>

#define N 10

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


//vou fazer funcoes de busca e de insercao para quando for percorrer o arquivo, utiliza-las



int buscaCargoPos(int codcargo)
{
    FILE *Ptrarq = fopen("funcionarios.dat", "rb");
    Regfunc dados;
    int pos=-1;
    if(!Ptrarq)
        printf("Erro ao abrir arquivo!\n");
    else
    {
        fread(&dados, sizeof(Regfunc), 1, Ptrarq);
        while(!feof(Ptrarq) && dados.codcargo != codcargo)
            fread(&dados, sizeof(Regfunc), 1, Ptrarq);

        if(!feof(Ptrarq) && dados.codcargo == codcargo)
        {
            fseek(Ptrarq, -sizeof(Regfunc), 1);
            pos = ftell(Ptrarq)/sizeof(Regfunc);
        }
        fclose(Ptrarq);
    }
    return pos;
}

//Agora vou fazer a busca do cargo na tabela de hashing para ser possivel pegar o nome

int hashCargo(int codcargo)
{
    return codcargo%N;
}

int buscaNomeCargo(int codcargo)
{
    int pos = buscaCargoPos(codcargo);
    int indice=-1;
    //Por enquanto devolve o indice inicial no hash
    if(pos >= 0)
        indice = hashCargo(codcargo);
    return indice;
}

//Construcao da lista ordenada pelo codigo

//Busca binaria do IR

//Insercao do codigo AVL

//Relatorio percorrendo as listas dinamicas e arquivos!





int main(void)
{

    return 0;
}
