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

//ABB em arquivo binario
struct regarv
{
    int esq, info, dir;
};typedef struct regarv Regarv;

//Insercao de uma informacao na arvore em disco
void inserir_ABB(int info, char caminho[])
{
    FILE *Ptrarq = fopen(caminho, "rb+");
    int achou = 0, pos=0, final=0;
    Regarv dados;
    if(!Ptrarq)
        printf("Erro ao abrir arquivo!\n");
    else
    {
        fseek(Ptrarq, 0, 2);
        final = ftell(Ptrarq)/sizeof(Regarv);

        fseek(Ptrarq, 0, 0);
        fread(&dados, sizeof(Regarv), 1, Ptrarq);
        while(!feof(Ptrarq) && !achou)
        {
            if(info < dados.info)
            {
                if(dados.esq == -1)
                {
                    fseek(Ptrarq, -sizeof(Regarv), 1);
                    dados.esq = final;
                    fwrite(&dados, sizeof(Regarv), 1, Ptrarq);
                    achou = 1;
                }
                else
                {
                    fseek(Ptrarq, dados.esq*sizeof(Regarv), 0);
                    fread(&dados, sizeof(Regarv), 1, Ptrarq);
                }
            }
            else
            {
                if(dados.dir == -1)
                {
                    fseek(Ptrarq, -sizeof(Regarv), 1);
                    dados.dir = final;
                    fwrite(&dados, sizeof(Regarv), 1, Ptrarq);
                    achou = 1;
                }
                else
                {
                    fseek(Ptrarq, dados.dir*sizeof(Regarv), 0);
                    fread(&dados, sizeof(Regarv), 1, Ptrarq);
                }
            }
        }
        fseek(Ptrarq, 0, 2);
        dados.info = info;
        dados.dir = dados.esq = -1;
        fwrite(&dados, sizeof(Regarv), 1, Ptrarq);
        fclose(Ptrarq);
    }
}


//Exibicao de uma varredura em nivel
void exibir_em_nivel(char caminho[])
{
    FILE *Ptrarq = fopen(caminho, "rb");
    Regarv dados;
    int pos;
    if(!Ptrarq)
        printf("Arquivo inexistente!\n");
    else
    {
        filaInt *f;
        inicializarFila(&f);
        fread(&dados, sizeof(Regarv), 1, Ptrarq);
        if(!feof(Ptrarq))
        {
            if(dados.esq > 0)
                enqueueInt(&f, dados.esq);
            if(dados.dir > 0)
                enqueueInt(&f, dados.dir);
            printf("%d ", dados.info);
            while(!filaVazia(f))
            {
                dequeueInt(&f, &pos);
                fseek(Ptrarq, pos*sizeof(Regarv), 0);
                fread(&dados, sizeof(Regarv), 1, Ptrarq);
                printf("%d ", dados.info);

                if(dados.esq > 0)
                    enqueueInt(&f, dados.esq);
                if(dados.dir > 0)
                    enqueueInt(&f, dados.dir);
            }
        }
        fclose(Ptrarq);
    }
}

//Excluir um nodo da arvore binaria

int main(void)
{
    return 0;
}
