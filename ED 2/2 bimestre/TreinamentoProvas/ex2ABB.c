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

//Para a exclusao eu terei 3 casos a tratar

//nenhum filho
//1 filho
//2 filhos (excluir o substituto e trocar de valor com o no)

void exclusaoABBDisco(int info, char caminho[])
{
   //Procura no arquivo o elemento a ser excluido, pegando o pai
   long posPai=-1, pos, i;
   int achou = 0, terminou=0, filho;
   Regarv dados, dadosPai;
   FILE *Ptrarq = fopen(caminho, "rb+");
   if(!Ptrarq)
        printf("Erro ao abrir arquivo!\n");

    else
    {
        fread(&dados, sizeof(Regarv), 1, Ptrarq);

        while(!feof(Ptrarq) && !achou && !terminou)
        {
            if(dados.info == info)
                achou = 1;
            
            else
            {
                posPai = ftell(Ptrarq)/sizeof(Regarv);
                posPai--;

                if(info < dados.info)
                {
                    if(dados.esq == -1)
                        terminou = 1;
                    else
                    {
                        fseek(Ptrarq, dados.esq*sizeof(Regarv), 0);
                        fread(&dados, sizeof(Regarv), 1, Ptrarq);
                    }
                }
                else
                {
                    if(dados.dir == -1)
                        terminou = 1;
                    else
                    {
                        fseek(Ptrarq, dados.dir*sizeof(Regarv), 0);
                        fread(&dados, sizeof(Regarv), 1, Ptrarq);
                    }
                }
            }
        }
        if(achou)
        {
            pos = ftell(Ptrarq)/sizeof(Regarv);
            pos--;

            if(dados.esq == -1 && dados.dir == -1) //significa que eh folha, entao exclui normalmente atualizando o pai
            {
                if(posPai != -1)
                {
                    fseek(Ptrarq, posPai*sizeof(Regarv), 0);
                    fread(&dados, sizeof(Regarv), 1, Ptrarq);

                    if(info < dados.info)
                        dados.esq = -1;
                    else
                        dados.dir = -1;
                    fseek(Ptrarq, posPai*sizeof(Regarv), 0);
                    fwrite(&dados, sizeof(Regarv), 1, Ptrarq);
                }
            }

            else if(dados.esq == -1 || dados.dir == -1) //Exclusao so com um filho
            {
                if(dados.esq == -1)
                    filho = dados.dir;
                else
                    filho = dados.esq;

                if(posPai != -1)
                {
                    fseek(Ptrarq, posPai*sizeof(Regarv), 0);
                    fread(&dadosPai, sizeof(Regarv), 1, Ptrarq);

                    if(dadosPai.esq == pos)
                        dadosPai.esq = filho;
                    else
                        dadosPai.dir = filho;

                    fseek(Ptrarq, posPai*sizeof(Regarv), 0);
                    fwrite(&dadosPai, sizeof(Regarv), 1, Ptrarq);
                }
                else
                {
                    //Coloca o filho na raiz e tira a posicao antiga dele
                    fseek(Ptrarq, filho*sizeof(Regarv), 0);
                    fread(&dados, sizeof(Regarv), 1, Ptrarq);
                    fseek(Ptrarq, 0, 0);
                    fwrite(&dados, sizeof(Regarv), 1, Ptrarq);
                    pos = filho;
                }
            }
            else //Exclusao com dois filhos
            {
                //Procura o menor da direita e guarda a posicao do pai dele
                posPai = pos;
                filho = dados.dir;
                fseek(Ptrarq, filho*sizeof(Regarv), 0);
                fread(&dadosPai, sizeof(Regarv), 1, Ptrarq);

                while(dadosPai.esq != -1)
                {
                    posPai = filho;
                    filho = dadosPai.esq;
                    fseek(Ptrarq, filho*sizeof(Regarv), 0);
                    fread(&dadosPai, sizeof(Regarv), 1, Ptrarq);
                }

                dados.info = dadosPai.info;
                if(posPai == pos)
                    dados.dir = dadosPai.dir;

                fseek(Ptrarq, pos*sizeof(Regarv), 0);
                fwrite(&dados, sizeof(Regarv), 1, Ptrarq);

                if(posPai != pos)
                {
                    //Guarda o indice do filho direito do substituto
                    i = dadosPai.dir;
                    fseek(Ptrarq, posPai*sizeof(Regarv), 0);
                    fread(&dadosPai, sizeof(Regarv), 1, Ptrarq);
                    dadosPai.esq = i;
                    fseek(Ptrarq, posPai*sizeof(Regarv), 0);
                    fwrite(&dadosPai, sizeof(Regarv), 1, Ptrarq);
                }

                pos = filho;
            }

            FILE *Ptrtemp = fopen("temp.dat", "wb");
            fseek(Ptrarq, 0, 0);
            fread(&dados, sizeof(Regarv), 1, Ptrarq);

            i = 0;
            while(!feof(Ptrarq))
            {
                if(i != pos)
                {
                    if(dados.esq > pos)
                        dados.esq--;
                    if(dados.dir > pos)
                        dados.dir--;
                    fwrite(&dados, sizeof(Regarv), 1, Ptrtemp);
                }
                i++;
                fread(&dados, sizeof(Regarv), 1, Ptrarq);
            }

            fclose(Ptrarq);
            fclose(Ptrtemp);
            remove(caminho);
            rename("temp.dat", caminho);
        }
        else
        {
            if(!achou)
                printf("Nao foi possivel achar o elemento!\n");
            fclose(Ptrarq);
        }
    }
}


int main(void)
{
    return 0;
}
