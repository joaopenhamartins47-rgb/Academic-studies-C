#include <stdio.h>
#include <stdlib.h>
#include "TADarvore.h"

typedef arvore Tree;


Tree *criaNo(int info)
{
    Tree *novo = (Tree*)malloc(sizeof(Tree));
    novo->esq = novo->dir = NULL;
    novo->info = info;

    return novo;
}

void rotacao_esq(Tree **P)
{
    //Se rotaciona pra esquerda, olha pra direita

    Tree *Q, *temp;
    Q = (*P)->dir;
    temp = Q->esq;

    //Faz a rotacao
    Q->esq = *P;
    (*P)->dir = temp;
    *P = Q;
}

void rotacao_direita(Tree **P)
{
    //Se rotaciona pra direita, olha pro da esquerda
    Tree *Q, *temp;
    Q = (*P)->esq;
    temp = Q->dir;

    //Faz a rotacao
    Q->dir = *P;
    (*P)->esq = temp;
    *P = Q;
}


//altura = max(esq,dir)+1

int altura(Tree *raiz)
{
    int esq, dir;

    if(raiz)
    {
        esq = altura(raiz->esq);
        dir = altura(raiz->dir);

        if(esq > dir)
            return esq + 1;
        else
            return dir + 1;
    }
    return 0;
}

//Conta a altura por niveis usando fila
int altura_iterativa(Tree *raiz)
{
    int h = 0;
    fila *f;
    Tree *aux;

    initF(&f);
    if(raiz)
    {
        enqueue(&f, raiz);
        enqueue(&f, NULL); //Marca o fim do nivel

        while(!isEmptyF(f))
        {
            dequeue(&f, &aux);
            if(aux)
            {
                if(aux->esq)
                    enqueue(&f, aux->esq);
                if(aux->dir)
                    enqueue(&f, aux->dir);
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



//Pai negativo, olha o filho da esquerda
//Pai positivo, olha o filho da direita
//Filho positivo, rotaciona a esquerda
//Filho negativo, rotaciona a direita
//Se sao sinais diferentes, rotaciona o filho e depois o pai

void insereAVL(Tree **raiz, int info, char *flag)
{
    //A ideia aqui eh inserir normalmente e depois rotacionar de acordo com as regras de rotacao
    int FB, FB_filho;
    //Recursividade
    if(!*raiz)
    {
        *raiz = criaNo(info);
        *flag = 1;
    }
    else if(info < (*raiz)->info)
        insereAVL(&(*raiz)->esq, info, &*flag);
    else 
        insereAVL(&(*raiz)->dir, info, &*flag);

    //Se ja foi inserido, faz os casos de balanceamento da AVL
    if(*flag == 1)
    {
        FB = altura((*raiz)->dir) - altura((*raiz)->esq);

        if(FB == 2)
        {
            *flag = 0;
            
            FB_filho = altura((*raiz)->dir->dir) - altura((*raiz)->dir->esq);

            if(FB_filho == 1)
                rotacao_esq(&*raiz);

            else //Quer dizer que eh negativo, entao rotaciona os 2
            {
                rotacao_direita(&(*raiz)->dir); //Primeiro rotaciona o filho
                rotacao_esq(&*raiz);
            }
            
        }
        else if(FB == -2)
        {
            *flag = 0;
            
            FB_filho = altura((*raiz)->esq->dir) - altura((*raiz)->esq->esq);

            if(FB_filho == -1)
                rotacao_direita(&*raiz);

            else //Caso pai -2 filho 1
            {
                rotacao_esq(&(*raiz)->esq); //Rotaciona o filho
                rotacao_direita(&*raiz);
            }
        }
    }
}

//Insercao AVL iterativa
void insere_AVL_iterativo(Tree **raiz, int info, char *flag)
{
    int FB, FB_filho;
    pilha *p;
    Tree *aux, *pai;
    *flag = 0;
    aux = *raiz;
    init(&p);
    if(!*raiz)
    {
        *raiz = criaNo(info);
        *flag = 1;
    }
    else
    {
        while(aux && !*flag)
        {
            push(&p, aux);
            if(info < (aux)->info)
            {
                if(!aux->esq)
                {
                    aux->esq = criaNo(info);
                    *flag = 1;
                }
                else
                    aux = aux->esq;
            }
    
            else
            {
                if(!aux->dir)
                {
                    aux->dir = criaNo(info);
                    *flag = 1;
                }
                else
                    aux = aux->dir;
            }
        }
    }
    if(*flag == 1)
    {
        while(!isEmpty(p) && *flag)
        {
            pop(&p, &aux);
            FB = altura(aux->dir) - altura(aux->esq);

            if(FB == 2 || FB == -2)
            {
                if(FB == 2)
                {
                    FB_filho = altura(aux->dir->dir) - altura(aux->dir->esq);

                    if(FB_filho == 1)
                        rotacao_esq(&aux);
                    else
                    {
                        rotacao_direita(&aux->dir);
                        rotacao_esq(&aux);
                    }
                }
                else
                {
                    FB_filho = altura(aux->esq->dir) - altura(aux->esq->esq);

                    if(FB_filho == -1)
                        rotacao_direita(&aux);
                    else //sinais diferentes
                    {
                        rotacao_esq(&aux->esq);
                        rotacao_direita(&aux);
                    }
                }

                if(isEmpty(p))
                    *raiz = aux;
                else
                {
                    pop(&p, &pai);
                    if(info < pai->info)
                        pai->esq = aux;
                    else
                        pai->dir = aux;
                }
                *flag = 0;
            }
        }
    }
    while(!isEmpty(p))
        pop(&p, &aux);
}


//Exclusao da AVL

//Para isso vou seguir com o mesmo padrao da insercao AVL iterativa, vou procurar empilhando e quando achar faco a exclusao, depois eu desempilho, verifico quais estao desbalanceados e faco as rotacoes

void exclusao_AVL_iterativo(Tree **raiz, int info)
{
    int flag = 0, FB, qtdeD, qtdeE, rotar = 0, FB_filho;
    Tree *aux = *raiz, *atual = NULL, *sub, *paisub, *pai, *raiz_antiga;
    pilha *p;
    init(&p);
    if(!*raiz)
        printf("Arvore vazia!\n");
    else
    {
        if((*raiz)->info == info)
            flag = 1;
        
        else
        {
            while(aux && aux->info != info)
            {
                push(&p, aux);
                if(info < aux->info)
                    aux = aux->esq;
                else
                    aux = aux->dir;
            }
            if(aux)
                flag = 1;
        
        }
        if(flag) //Significa que achou
        {
            //Faz a exclusao
            if(!aux->esq && !aux->dir) //Eh folha
            {
                if(aux == *raiz)
                    *raiz = NULL;
                else
                {
                    pop(&p, &atual); //pega o pai
                    if(aux->info < atual->info)
                        atual->esq = NULL;
                    else
                        atual->dir = NULL;
                }
                free(aux);
                rotar = 1;
            }
            else if(!aux->esq || !aux->dir) //Tem um filho
            {
                if(aux->esq)
                    sub = aux->esq;
                else
                    sub = aux->dir;

                if(aux == *raiz)
                    *raiz = sub;
                else
                {
                    pop(&p, &atual);
                    if(aux->info < atual->info)
                        atual->esq = sub;
                    else
                        atual->dir = sub;
                }
                free(aux);
                rotar = 1;
            }
            else
            {
                //Procura o menor da direita e guarda o pai do substituto
                paisub = aux;
                sub = aux->dir;
                push(&p, paisub);
                while(sub->esq)
                {
                    paisub = sub;
                    push(&p, paisub);
                    sub = sub->esq;
                }

                aux->info = sub->info;
                if(paisub == aux)
                    paisub->dir = sub->dir;
                else
                    paisub->esq = sub->dir;

                pop(&p, &atual);
                free(sub);
                rotar = 1;
            }
        }
        else
            printf("Nao foi possivel achar o elemento!\n");

        //Comeca pelo pai do no removido e sobe ate a raiz
        while(rotar && atual)
        {
            pai = NULL;
            if(!isEmpty(p))
                pop(&p, &pai);

            qtdeD = altura_iterativa(atual->dir);
            qtdeE = altura_iterativa(atual->esq);

            FB = qtdeD - qtdeE;

            if(FB < -1 || FB > 1)
            {
                raiz_antiga = atual;
                if(FB > 1) //Olha o filho da direita
                {
                    FB_filho = altura_iterativa(atual->dir->dir) - altura_iterativa(atual->dir->esq);

                    if(FB_filho == -1) //sinais diferentes
                    {
                        rotacao_direita(&atual->dir);
                        rotacao_esq(&atual);
                    }
                    else
                        rotacao_esq(&atual);
                }
                else //se for -2
                {
                    FB_filho = altura_iterativa(atual->esq->dir) - altura_iterativa(atual->esq->esq);

                    if(FB_filho == 1) //sinais diferentes
                    {
                        rotacao_esq(&atual->esq);
                        rotacao_direita(&atual);
                    }
                    else
                        rotacao_direita(&atual);
                }
                //Depois do balanceamento faz a ligacao
                if(!pai)
                    *raiz = atual;
                else if(pai->esq == raiz_antiga)
                    pai->esq = atual;
                else
                    pai->dir = atual;
            }
            atual = pai;
        }
        
    }

    //Libera a pilha se a busca nao encontrou o elemento
    while(!isEmpty(p))
        pop(&p, &atual);
}


//Exercicio AVL: Conta folhas
int conta_folhas_AVL(Tree *raiz)
{
    if(raiz)
    {
        if(!raiz->esq && !raiz->dir)
            return 1;
        return conta_folhas_AVL(raiz->esq) + conta_folhas_AVL(raiz->dir);
    }
    return 0;
}

//Exercicio AVL: Achar maior elemento
int maior_elemento(Tree *raiz)
{
    if (!raiz)
    {
        printf("Arvore vazia!\n");
        return 0;
    }

    while (raiz->dir) 
        raiz = raiz->dir;
    

    return raiz->info;
}





int main(void)
{
    return 0;
}
