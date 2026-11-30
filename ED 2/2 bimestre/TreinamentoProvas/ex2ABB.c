#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <TADarvore.h>


typedef arvore Tree;

Tree *criaNo(int info)
{
    Tree *novo = (Tree*)malloc(sizeof(Tree));

    novo->esq = novo->dir = NULL;
    novo->info = info;
    return novo;
}

void inserir(Tree **raiz, int info)
{
    if(!*raiz)
        *raiz = criaNo(info);
    else
    {
        if(info < (*raiz)->info)
            inserir(&(*raiz)->esq, info);
        else
            inserir(&(*raiz)->dir, info);
    }
}


void insercao_ABB_vetor(Tree **raiz, int vet[], int inicio, int fim)
{
    //Vou fazer recursivo
    if(inicio <= fim)
    {
        int meio = (inicio+fim)/2;
        inserir(&*raiz, vet[meio]);

        insercao_ABB_vetor(&*raiz, vet, inicio, meio-1);
        insercao_ABB_vetor(&*raiz, vet, meio+1, fim);
    }  
}

int main(void)
{
    return 0;
}