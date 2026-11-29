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

int buscaCargoHash(FILE *Ptrarq, int codcargo, Regcargo *cargo)
{
    Regcargo dados;
    int end, terminou=0, achou=0;

    if(Ptrarq && codcargo > 0)
    {
        end = hashCargo(codcargo);
        fseek(Ptrarq, end*sizeof(Regcargo), 0);
        fread(&dados, sizeof(Regcargo), 1, Ptrarq);

        while(!feof(Ptrarq) && !terminou)
        {
            if(dados.codcargo == codcargo)
            {
                *cargo = dados;
                achou = 1;
                terminou = 1;
            }
            else if(dados.elo == 0)
                terminou = 1;
            else
            {
                fseek(Ptrarq, dados.elo*sizeof(Regcargo), 0);
                fread(&dados, sizeof(Regcargo), 1, Ptrarq);
            }
        }
    }

    return achou;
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

int buscaCargoLista(Listaor *L, int codcargo)
{
    int achou=0;

    while(L && !achou)
    {
        if(L->codcargo == codcargo)
            achou = 1;
        else
            L = L->prox;
    }

    return achou;
}

Listaor *criaNo(int cod)
{
    Listaor *novo = (Listaor*)malloc(sizeof(Listaor));
    novo->codcargo = cod;
    novo->prox = NULL;
    novo->raiz = NULL;
    return novo;
}

//insercao ordenada da lista
void inserirNaLista(Listaor **L, int cod)
{
    Listaor *novo;
    Listaor *aux = *L, *ant = NULL;
    novo = criaNo(cod);
    if(!*L)
        *L = novo;
    else
    {
        //Faz a busca para achar a posicao certa
        while(aux && cod > aux->codcargo)
        {
            ant = aux;
            aux = aux->prox;
        }

        if(!ant)
        {
            novo->prox = *L;
            *L = novo;
        }
        else
        {
            ant->prox = novo;
            novo->prox = aux;
        }
    }
}

//Construcao da lista ordenada pelo codigo

void construir_lista_ordenada(Listaor **L)
{
    FILE *Ptrarq = fopen("funcionarios.dat", "rb");
    Regfunc dados;
    int tem=0;
    if(!Ptrarq)
        printf("Erro ao abrir arquivo!\n");
    else
    {
        fread(&dados, sizeof(Regfunc), 1, Ptrarq);
        while(!feof(Ptrarq))
        {
            tem = buscaCargoLista(*L, dados.codcargo);

            if(!tem)
                inserirNaLista(L, dados.codcargo);

            fread(&dados, sizeof(Regfunc), 1, Ptrarq);
        }
        fclose(Ptrarq);
    }
}

Tree *criaNoArvore(int info)
{
    Tree *novo = (Tree*)malloc(sizeof(Tree));
    novo->esq = novo->dir = NULL;
    novo->info = info;

    return novo;
}

int alturaIterativo(Tree *raiz)
{
    int h=0;
    fila *f;
    initF(&f);
    if(raiz)
    {
        enqueue(&f, raiz);
        enqueue(&f, NULL);
        while(!isEmptyF(f))
        {
            dequeue(&f, &raiz);
            if(raiz)
            {
                if(raiz->esq)
                    enqueue(&f, raiz->esq);
                if(raiz->dir)
                    enqueue(&f, raiz->dir);
            }
            else
            {
                h++;
                if(!isEmptyF(f))
                    enqueue(&f, NULL);
            }
        }
    }
    return h;
}

void rotacao_esq(Tree **P)
{
    //olha o da direita
    Tree *Q, *temp;
    Q = (*P)->dir;
    temp = Q->esq;

    Q->esq = *P;
    (*P)->dir = temp;
    *P = Q;
}

void rotacao_dir(Tree **P)
{
    Tree *Q, *temp;

    Q = (*P)->esq;
    temp = Q->dir;

    Q->dir = *P;
    (*P)->esq = temp;
    *P = Q;
}

//Insercao do codigo AVL
void insercao_AVL_Iterativo(Tree **raiz, int info)
{
    int FB, FB_filho, flag=0, qtdeD, qtdeE;
    Tree *aux = *raiz, *pai, *raiz_antiga;
    pilha *p;
    init(&p);
    if(!*raiz)
    {
        *raiz = criaNoArvore(info);
        flag = 1;
    }

    while(aux && !flag)
    {
        if(info < aux->info)
        {
            if(!aux->esq)
            {
                aux->esq = criaNoArvore(info);
                flag = 1;
            }
            else
            {
                push(&p, aux);
                aux = aux->esq;
            }

        }
        else
        {
            if(!aux->dir)
            {
                aux->dir = criaNoArvore(info);
                flag = 1;
            }
            else
            {
                push(&p, aux);
                aux = aux->dir;
            }
        }
    }
    if(flag)
    {
        //Faz o algoritmo de altura e de rotacoes da AVL para manter balanceado
        aux = NULL;
        if(!isEmpty(p))
            pop(&p, &aux);

        while(aux)
        {
            pai = NULL;
            if(!isEmpty(p))
                pop(&p, &pai);

            qtdeD = qtdeE = FB = 0;

            qtdeD = alturaIterativo(aux->dir);
            qtdeE = alturaIterativo(aux->esq);

            FB = qtdeD - qtdeE;

            if(FB < -1 || FB > 1)
            {
                raiz_antiga = aux;
                //Ai conta o FB filho

                if(FB < -1) //Se ele for negativo, olha o filho da esquerda
                {
                    FB_filho = alturaIterativo(aux->esq->dir) - alturaIterativo(aux->esq->esq);

                    if(FB_filho == -1)
                    {
                        rotacao_dir(&aux);
                    }
                    else
                    {
                        rotacao_esq(&aux->esq);
                        rotacao_dir(&aux);
                    }
                }
                else //2
                {
                    FB_filho = alturaIterativo(aux->dir->dir) - alturaIterativo(aux->dir->esq);

                    if(FB_filho == 1)
                    {
                        rotacao_esq(&aux);
                    }
                    else
                    {
                        rotacao_dir(&aux->dir);
                        rotacao_esq(&aux);
                    }
                }
                if(!pai)
                    *raiz = aux;
                else if(pai->esq == raiz_antiga)
                    pai->esq = aux;
                else
                    pai->dir = aux;
            }
            aux = pai;
        }
    }
}

//Colocar as informacoes das posicoes dos funcionarios na arvore AVL, percorrendo o arquivo
void construirAVLarq(Listaor *L)
{
    FILE *Ptrarq = fopen("funcionarios.dat", "rb");
    Regfunc dados;
    int pos=0;
    if(!Ptrarq)
        printf("Erro ao abrir arquivo!\n");
    else
    {
        while(L)
        {
            fseek(Ptrarq, 0, 0);
            fread(&dados, sizeof(Regfunc), 1, Ptrarq);
            while(!feof(Ptrarq))
            {
                pos = ftell(Ptrarq)/sizeof(Regfunc);
                pos--;
                if(dados.codcargo == L->codcargo)
                    insercao_AVL_Iterativo(&L->raiz, pos);
                
                fread(&dados, sizeof(Regfunc), 1, Ptrarq);
            }
            L = L->prox;
        }
        fclose(Ptrarq);
    }
}

//Busca binaria do IR (retorna a posicao no arq)
int buscaBinIR(FILE *Ptrarq, int cod)
{
    fseek(Ptrarq, 0, 2);
    RegIRRF dados;
    int fim = ftell(Ptrarq)/sizeof(RegIRRF);
    int inicio = 0;
    int meio, achou = -1;
    fim--;

    while(inicio <= fim && achou == -1)
    {
        meio = inicio+(fim-inicio)/2;

        fseek(Ptrarq, meio*sizeof(RegIRRF), 0);
        fread(&dados, sizeof(RegIRRF), 1, Ptrarq);

        if(dados.categoriaIR == cod)
            achou = meio;
        else if(cod < dados.categoriaIR)
            fim = meio-1;
        else
            inicio = meio+1;
    }
    return achou;

}



//Relatorio percorrendo as listas dinamicas e arquivos!

//Ordem do relatorio:
//Cod, Nome, cargo, salarioBase, aliquota, IRRF, SalarioLiquido

void relatorio(Listaor *L)
{
    int pos;
    FILE *Ptrarq = fopen("funcionarios.dat", "rb");
    FILE *PtrarqIRRF = fopen("IRRF.dat", "rb");
    FILE *PtrarqCargo = fopen("cargos.dat", "rb");
    Regfunc dados;
    Regcargo cargo;
    RegIRRF dadosIRRF;
    float IRFF=0;
    float salarioLiquido=0;
    Tree *raiz;
    fila *f;
    initF(&f);
    if(!Ptrarq || !PtrarqIRRF || !PtrarqCargo)
        printf("Erro ao abrir arquivo!\n");
    else
    {
        printf("### - Cod, Nome, cargo, salarioBase, aliquota, IRRF, SalarioLiquido - ###");
        while(L)
        {
            raiz = L->raiz;
            if(raiz)
                enqueue(&f, raiz);
            while(!isEmptyF(f))
            {
                dequeue(&f, &raiz);

                fseek(Ptrarq, raiz->info*sizeof(Regfunc), 0);
                fread(&dados, sizeof(Regfunc), 1, Ptrarq);

                if(!feof(Ptrarq) && buscaCargoHash(PtrarqCargo, dados.codcargo, &cargo))
                {
                    pos = buscaBinIR(PtrarqIRRF, cargo.categoriaIR);
                    if(pos >= 0)
                    {
                        fseek(PtrarqIRRF, pos*sizeof(RegIRRF), 0);
                        fread(&dadosIRRF, sizeof(RegIRRF), 1, PtrarqIRRF);

                        IRFF = cargo.salarioBase*dadosIRRF.aliquota;
                        salarioLiquido = cargo.salarioBase-IRFF;

                        printf("%d - %s\t", dados.matricula, dados.nome);
                        printf("%s\t %.2f", cargo.nome, cargo.salarioBase);
                        printf("%f\t", dadosIRRF.aliquota);
                        printf("%.2f\t %.2f", IRFF, salarioLiquido);
                    }
                }

                if(raiz->esq)
                    enqueue(&f, raiz->esq);
                if(raiz->dir)
                    enqueue(&f, raiz->dir);
            }

            L = L->prox;
        }
    }

    if(Ptrarq)
        fclose(Ptrarq);
    if(PtrarqIRRF)
        fclose(PtrarqIRRF);
    if(PtrarqCargo)
        fclose(PtrarqCargo);
}





int main(void)
{

    return 0;
}
