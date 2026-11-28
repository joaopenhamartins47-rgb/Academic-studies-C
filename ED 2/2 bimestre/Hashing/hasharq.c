#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

//Estrutura de dados para hash e arquivo

//hash
struct caixa
{
    int chave, pos;
    struct caixa *prox;
}; typedef struct caixa Caixa;


//Arquivo
struct Tpreg
{
    int codigo;
    char nome[100];
    char status;
};typedef struct Tpreg tpreg;

//Para inserir no arquivo usando hashing, precisarei de 4 funcoes auxiliares:

//1 - A hash pra definir em qual posicao ela devera ser inserida

//2 - Insere ordenado, que insere o dado ordenado na posicao do hash

//3 - Inicializar o vetor de ponteiros

//4 - Busca indexada no hash

#define N 4

void init_vet(Caixa *vet[N])
{
    int i;
    for(i=0;i<N;i++)
        vet[i] = NULL;
}

int hash(int cod)
{
    return cod%N;
}

Caixa *criaCaixa(int cod, int registro)
{
    Caixa *novo = (Caixa*)malloc(sizeof(Caixa));
    novo->chave = cod;
    novo->pos = registro;
    novo->prox = NULL;

    return novo;
}

void insere_ordenado(Caixa **inicio, int cod, int registro)
{
    Caixa *aux = *inicio;
    Caixa *ant = NULL;
    Caixa *novo = criaCaixa(cod, registro);
    if(!aux || cod < aux->chave)
    {
        novo->prox = *inicio;
        *inicio = novo;
    }
    else
    {
        ant = aux;
        aux = aux->prox;
        while(aux && aux->chave < cod)
        {
            ant = aux;
            aux = aux->prox;
        }

        ant->prox = novo;
        novo->prox = aux;
    }
}

Caixa* busca_indexada(Caixa *inicio, int cod)
{
    while(inicio && inicio->chave != cod)
        inicio = inicio->prox;

    return inicio;
}

//Funcao para inserir a caixa utilizando hashing no arquivo

void insere_hash(tpreg reg, Caixa *T[N])
{
    int end;
    FILE *Ptrarq = fopen("arqHash.dat", "ab");

    end = hash(reg.codigo);
    if(busca_indexada(T[end], reg.codigo))
        printf("Chave ja existe!\n");
    else
    {
        fwrite(&reg, sizeof(tpreg), 1, Ptrarq);
        insere_ordenado(&T[end], reg.codigo, ftell(Ptrarq)/sizeof(tpreg)-1); // -1 pq ele ta um a frente, por causa do fwrite
    }
    fclose(Ptrarq);
}

//-------------------------------------------------------------------------------------------------------
//Insere hash utilizando o elo, que eh o registro pai que deve apontar para a area de extensao (overflow)

//Vou precisar de uma funcao que inicializa todos os registros no arq de tamanho n com codigo zero

struct Tphash
{
    int codigo, status, elo;
    char nome[50];
};typedef struct Tphash tphash;

void init_arq()
{
    FILE *Ptrarq = fopen("arqHash.dat", "wb");

    tphash reg;
    reg.codigo = 0;
    strcpy(reg.nome, "");
    reg.status = 0;
    reg.elo = 0;
    int i;
    for(i = 0; i<N; i++)
    {
        fwrite(&reg, sizeof(tphash), 1, Ptrarq);
    }
    fclose(Ptrarq);
}

//Tambem vou precisar de uma funcao busca_hash, que precura na posicao do arq se tem aquele codigo, atraves dos elos enquanto for diferente de 0

void busca_hash(FILE *Ptrarq, int end, int cod, int *achou)
{
    int terminou = 0;
    *achou = 0;
    tphash reg;
    fseek(Ptrarq, end*sizeof(tphash), 0);
    fread(&reg, sizeof(tphash), 1, Ptrarq);
    while(!feof(Ptrarq) && !terminou)
    {
        if(reg.codigo != cod)
        {
            if(reg.elo == 0)
                terminou = 1;
            else
            {
                fseek(Ptrarq, reg.elo*sizeof(tphash), 0);
                fread(&reg, sizeof(tphash), 1, Ptrarq);
            }
        }
        else
        {
            terminou = 1;
            *achou = 1;
        }
    }
}


//Nessa funcao as informacoes do registro ja vou ter por parametro, so vou precisar fazer essas verificacoes e atualizar o registro do pai

void insereArqHash(tphash reg)
{
    tphash regdad;

    int end, achou;

    FILE *Ptrarq = fopen("arqHash.dat", "rb+");
    if(!Ptrarq)
        printf("Erro ao abrir arquivo!");
    else
    {
        end = hash(reg.codigo);

        //Vou ler o arq no endereco do hash para saber onde tenho que inserir

        fseek(Ptrarq, end*sizeof(tphash), 0);
        fread(&regdad, sizeof(tphash), 1, Ptrarq);

        if(regdad.codigo == 0) //significa que ta vazio, entao insere
        {
            fseek(Ptrarq, end*sizeof(tphash), 0);
            fwrite(&reg, sizeof(tphash), 1, Ptrarq);
        }
        else //colisao, caso tenha elo
        {
            busca_hash(Ptrarq, end, reg.codigo, &achou);
            if(!achou) //insere
            {
                reg.elo = regdad.elo; //Pega o ultimo elo antes de inserir e coloca no reg atual
                
                //insere no final e depois atualiza o pai
                fseek(Ptrarq, 0, 2);

                regdad.elo = ftell(Ptrarq)/sizeof(tphash) -1;

                fwrite(&reg, sizeof(tphash), 1, Ptrarq);

                //insere o pai
                fseek(Ptrarq, end*sizeof(tphash), 0);
                fwrite(&regdad, sizeof(tphash), 1, Ptrarq);
            }
            else
                printf("Chave ja existente!");
        }
        fclose(Ptrarq);
    }
}

//Exclui um registro pelo codigo, coloca o ultimo no lugar dele e trunca o arquivo
//Depois vou fazer a exclusao dos registros com status 0

void reorganiza(int cod)
{
    tphash dados, ultimoDado;
    int pos=0;
    long posUltimo, tamRegistro = sizeof(tphash);
    FILE *Ptrarq = fopen("hashArq.txt", "rb+");
    if(!Ptrarq)
        printf("Erro ao abrir arquivo!\n");
    else
    {
        //Procura no arquivo o codigo
        fread(&dados, sizeof(tphash), 1, Ptrarq);
        while(!feof(Ptrarq) && dados.codigo != cod)
        {
            fread(&dados, sizeof(tphash), 1, Ptrarq);
            pos++;
        }
        if(!feof(Ptrarq)) //quer dizer que achou
        {
            fseek(Ptrarq, 0, 2);
            posUltimo = ftell(Ptrarq) - tamRegistro;
            if(pos*tamRegistro != posUltimo)
            {
                fseek(Ptrarq, posUltimo, 0);
                fread(&ultimoDado, sizeof(tphash), 1, Ptrarq);
                fseek(Ptrarq, pos*tamRegistro, 0);
                fwrite(&ultimoDado, sizeof(tphash), 1, Ptrarq);
                fflush(Ptrarq);
            }

            ftruncate(fileno(Ptrarq), posUltimo);
        }
        else
            printf("Nao foi possivel achar o elemento!\n");
        fclose(Ptrarq);
    }
}

//Exclusao de todos com status 0, utilizamos pra isso two pointers em arquivos, um no inicio e outro no final

void reorganizaGeral()
{
    int i, pos;
    tphash dados, dadosPos;
    FILE *Ptrarq = fopen("hashArq.dat", "rb+");

    if(!Ptrarq)
        printf("Erro ao abrir arquivo!\n");
    else
    {
        fseek(Ptrarq, 0, 2);
        pos = ftell(Ptrarq)/sizeof(tphash);
        pos--;

        for(i = 0; i < pos; i++)
        {
            fseek(Ptrarq, i*sizeof(tphash), 0);
            fread(&dados, sizeof(tphash), 1, Ptrarq);

            if(!dados.status)
            {
                fseek(Ptrarq, pos*sizeof(tphash), 0);
                fread(&dadosPos, sizeof(tphash), 1, Ptrarq);

                while(pos > i && !dadosPos.status)
                {
                    pos--;
                    fseek(Ptrarq, pos*sizeof(tphash), 0);
                    fread(&dadosPos, sizeof(tphash), 1, Ptrarq);
                }

                if(pos > i)
                {
                    fseek(Ptrarq, i*sizeof(tphash), 0);
                    fwrite(&dadosPos, sizeof(tphash), 1, Ptrarq);
                }

                pos--;
            }
        }

        if(i == pos)
        {
            fseek(Ptrarq, i*sizeof(tphash), 0);
            fread(&dados, sizeof(tphash), 1, Ptrarq);
            if(!dados.status)
                pos--;
        }

        ftruncate(fileno(Ptrarq), (pos + 1)*sizeof(tphash));
        fclose(Ptrarq);
    }
}




int main(void)
{
    return 0;
}
