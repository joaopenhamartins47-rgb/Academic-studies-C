struct Arvore
{
    int info;
    struct Arvore *esq, *dir;
};typedef struct Arvore arvore;

struct Pilha
{
    arvore *info;
    struct Pilha *prox;
};
typedef struct Pilha pilha;

struct Fila
{
    arvore *info;
    struct Fila *prox;
};typedef struct Fila fila;

void initF(fila **f)
{
    *f = NULL;
}

void enqueue(fila **f, arvore *info)
{
    fila *novo, *aux;

    novo = (fila*)malloc(sizeof(fila));

    novo->info = info;
    novo->prox = NULL;

    if (*f == NULL)
        *f = novo;
    else
    {
        aux = *f;

        while (aux->prox != NULL)
            aux = aux->prox;

        aux->prox = novo;
    }
}

void dequeue(fila **f, arvore **info)
{
    fila *aux;

    aux = *f;
    *info = aux->info;

    *f = aux->prox;

    free(aux);

}

int isEmptyF(fila *f)
{
    return f == NULL;
}

void init(pilha **p)
{
    *p = NULL; 
}

void push(pilha **topo, arvore *info)
{
    pilha *novo = (pilha*) malloc(sizeof(pilha));

    if(novo != NULL)
    {
        novo->info = info;
        novo->prox = *topo;
        *topo = novo;
    }
}

void pop(pilha **topo, arvore **removido)
{
    pilha *aux;

    if(*topo)
    {
        aux = *topo;
        *removido = aux->info;
        *topo = aux->prox;
        free(aux);
    }

    
}

char isEmpty(pilha *topo)
{
    return topo == NULL;
}

struct NoFila
{
    int valor;
    struct NoFila *seguinte;
};
typedef struct NoFila filaInt;

void inicializarFila(filaInt **f)
{
    *f = NULL;
}

void inserirFila(filaInt **f, int valor)
{
    filaInt *novo, *aux;

    novo = (filaInt*) malloc(sizeof(filaInt));

    novo->valor = valor;
    novo->seguinte = NULL;

    if (*f == NULL)
        *f = novo;
    else
    {
        aux = *f;

        while (aux->seguinte != NULL)
            aux = aux->seguinte;

        aux->seguinte = novo;
    }
}

void enqueueInt(filaInt **f, int valor)
{
    inserirFila(f, valor);
}

int removerFila(filaInt **f, int *valor)
{
    filaInt *aux;

    if (*f == NULL)
        return 0;

    aux = *f;
    *valor = aux->valor;

    *f = aux->seguinte;

    free(aux);

    return 1;
}

int dequeueInt(filaInt **f, int *valor)
{
    return removerFila(f, valor);
}

int filaVazia(filaInt *f)
{
    return f == NULL;
}

