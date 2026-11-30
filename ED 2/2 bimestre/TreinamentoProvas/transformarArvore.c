#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <TADarvore.h>

typedef arvore Tree;

void transformar_arvore(Tree **raiz)
{
    Tree *ant=NULL, *aux= *raiz;
    fila *f, *f2;
    pilha *p;
    init(&p);
    initF(&f);
    initF(&f2);
    if(*raiz)
    {
        enqueue(&f, aux);
        enqueue(&f2, aux);
    }
    
    while(!isEmptyF(f))
    {
        dequeue(&f, &aux);
        if(aux->esq)
        {
            enqueue(&f, aux->esq);
            enqueue(&f2, aux->esq);
        }
        if(aux->dir)
        {
            enqueue(&f, aux->dir);
            enqueue(&f2, aux->dir);
        }
    }
    while(!isEmptyF(f2))
    {
        dequeue(&f2, &aux);
        push(&p, aux);
    }

    //Agora sim eu faco as manipulacoes pra transformar em lista

    while(!isEmpty(p))
    {
        pop(&p, &aux);

        
        aux->dir = NULL;
        aux->esq = ant;

        if(ant)
            ant->dir = aux;
        else
            *raiz = aux;
        ant = aux;
        
    }
}

//Utilizando pos ordem com 2 pilhas
void transformar_arvore_posOrdem(Tree **raiz)
{
    pilha *p, *p2;
    init(&p);
    init(&p2);
    Tree *aux = *raiz, *ant=NULL;
    if(*raiz)
        push(&p, aux);
    
    while(!isEmpty(p))
    {
        pop(&p, &aux);
        push(&p2, aux);
        if(aux->esq)
            push(&p, aux->esq);
        if(aux->dir)
            push(&p, aux->dir);
    }

    //Agora as ligacoes

    while(!isEmpty(p2))
    {
        pop(&p2, &aux);

        aux->dir = NULL;
        aux->esq = ant;

        if(ant)
            ant->dir = aux;
        else
            *raiz = aux;

        ant = aux;
    }
}


int main(void)
{
    return 0;
}