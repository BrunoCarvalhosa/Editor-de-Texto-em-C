#ifndef BrunocarvalhoFuncoes_H
#define BrunocarvalhoFuncoes_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include<conio.h>
#include<windows.h>
#include<locale.h>
#define TAM 86

//Todas as funções básicas de operação tanto na lista estática, quanto na dinâmica foram baseadas nos
//materiais disponibilizados na disciplina de ED1C3, portanto acredito que não precisa tantos comentários
//explicando as funconalidades e objetivos das mesmas, pois é de conhecimento do professor. Desta maneira
//fiz apenas algumas observações pontuais

//Este Programa sempre retorna 1 caso a função seja verdadeira ou executada com sucesso
//e 0 para caso seja falso ou tenha alguma falha para executar as funções.

///FUNÇÕES txt ESTATICA
typedef struct stxt
{
    char caracter[TAM+1];
    int n;
} LINHA;


void inicializar_linha(LINHA *linha)
{
    linha->n = -1;
}

int cheia(LINHA *linha)
{
    if(linha->n == TAM-1)
        return 1;
    return 0;
}

int vazia(LINHA *linha)
{
    if(linha->n == -1)
        return 1;
    return 0;
}

int posicao_valida(LINHA *linha, int tipo, int posicao)
{
    //verifica se a posição é válida para inserir, remover, etc...
    //se for para inserir deve ser 1 e para outra coisa 0
    if (posicao >= 0 && posicao <= linha->n + tipo)
        return 1;
    return 0;
}

int inserir_posicao(LINHA *linha, char caracter, int posicao)
{
    int i;
    if (!cheia(linha))
    {
        if(posicao_valida(linha,1,posicao))
        {
            for (i = linha->n + 1; i >= posicao; i--)
                linha->caracter[i] = linha->caracter[i - 1];
            linha->caracter[posicao] = caracter;
            linha->n++;
            return 1;
        }
    }
    return 0;
}

int inserir_fim(LINHA *linha, char caracter)
{
    int i;
    if (!cheia(linha))
    {
        linha->n++;
        linha->caracter[linha->n] = caracter;
    }
    return 0;
}

int remover_posicao(LINHA *linha, int posicao)
{
    int i;
    if (!vazia(linha))
    {
        if(posicao_valida(linha,0,posicao))
        {
            for (i = posicao; i < linha->n; i++)
            {
                linha->caracter[i] = linha->caracter[i + 1];
            }
            linha->n--;
            return 1;
        }
    }
    return 0;

}

char remover_fim(LINHA *linha)
{
    char aux = '0';
    if (!vazia(linha))
    {
        aux = linha->caracter[linha->n];
        linha->n--;
        return aux;
    }
    return aux;

}

int exibir(LINHA *linha)
{
    int i;
    if (!vazia(linha))
    {
        for (i = 0; i <= linha->n; i++)
        {
            printf("%c", linha->caracter[i]);
        }
        return 1;
    }
    return 0;
}

///FUNÇÕES txt (LISTA DINÂMICA CIRCULAR)

typedef struct stxtCircular
{
    LINHA linha;
    struct stxtCircular *next;
    struct stxtCircular *back;

} TEXTO;

TEXTO *getnode()
{
    TEXTO *NO = (TEXTO *)malloc(sizeof(TEXTO));
    if (NO != NULL)
    {
        inicializar_linha(&NO->linha);
        NO->next = NULL;
        NO->back = NULL;
    }
    return NO;
}

void freenode(TEXTO *q)
{
    free(q);
}

void inicializar(TEXTO **txt)
{
    TEXTO *q;

    q = getnode();
    // Coloco um valor inválido para saber que este é o nó cabeçalho
    q->linha.n = -10;
    q->next = q;
    q->back = q;

    *txt = q;
}

int empty(TEXTO *txt)
{
    if(txt->linha.n == -10 && txt->next->linha.n == -10)
        return 1;
    return 0;
}

int criar_nova_linha_no_fim(TEXTO **txt)
{
    TEXTO *q;
    TEXTO *aux;

    q = getnode();
    if (q != NULL)
    {
        //Circular, então o ponteiro da ultima linha aponta para a primeira linha
        q->next = *txt;
        //o back da última linha aponta para a penúltima
        q->back = (*txt)->back;

        if (empty((*txt)->next))
        {
            (*txt)->next = q;
        }
        //a penultima linha aponta para a última
        (*txt)->back->next = q;
        //o back da primeira linha aponta para a última
        (*txt)->back = q;
        return 1;
    }
    //erro de alocação do nó
    return 0;
}

int criar_nova_linha_no_meio(TEXTO **txt, int posicao)
{
    TEXTO *q, *aux;
    int i;
    q = getnode();
    if (q != NULL)
    {
        aux = (*txt)->next;
        for (i = 0; i < posicao; i++)
        {
            aux = aux->next;
        }
        q->next = aux;
        q->back = aux->back;
        aux->back->next = q;
        aux->back = q;
        return 1;
    }
    return 0;
}

int remove_primeira_linha(TEXTO **txt)
{
    TEXTO *q;

    if(!empty((*txt)->next))
    {
        q = (*txt)->next;
        //Caso tenha 1 elemento
        if(q->next == *txt)
        {
            (*txt)->next = *txt;
            (*txt)->back = *txt;
            //Caso tenha mais elementos
        }
        else
        {
            (*txt)->next = (*txt)->next->next;
            (*txt)->next->back = *txt;
        }
        freenode(q);
        return 1;
    }
    //Falha ao remover pois não existe nenhuma linha
    return 0;
}

int remove_ultima_linha(TEXTO **txt)
{
    TEXTO *q;

    if(!empty((*txt)->next))
    {
        q = (*txt)->back;
        //Caso tenha 1 elemento
        if(q->back == *txt)
        {
            (*txt)->next = *txt;
            (*txt)->back = *txt;
            //Caso tenha mais elementos;
        }
        else
        {
            //Troca o next do penultimo elemento que aponta para o ultimo, que vai ser removido
            // e aponta para o primeiro
            (*txt)->back->back->next = *txt;
            // Troca o back do primeiro elemento que aponta para o ultimo, que vai ser removido
            // e aponta para o penultimo que vai passar a ser o ultimo.
            (*txt)->back = (*txt)->back->back;
        }
        freenode(q);
        return 1;
    }
    //Lista vazia
    return 0;
}

int remove_linha_meio(TEXTO **txt, int posicao)
{
    TEXTO *q, *anterior;
    int i;

    if (!empty((*txt)->next))
    {
        q = (*txt)->next;

        for (i = 0; i < posicao; i++)
        {
            q = q->next;
        }
        if (q->next == *txt && q->back == *txt)
        {
            (*txt)->next = *txt;
            (*txt)->back = *txt;
        }
        else
        {
            anterior = q->back;
            anterior->next = q->next;
            q->next->back = anterior;
        }

        freenode(q);
        return 1;
    }

    // Falha ao remover, pois a lista(texto) está vazia ou a posição é inválida
    return 0;
}

int exibir_todas_linhas(TEXTO *txt)
{
    TEXTO *aux;
    int linha = 6;
    int coluna = 12;
    int i= 0;
    if (empty(txt->next))
        return 0;
    aux = txt->next;

    do
    {
        linhaCol(linha, coluna);
        exibir(&(aux->linha));
        //printf("\n");
        aux = aux->next;
        linha++;
    }
    while (aux->linha.n != -10);
    return 1;
}

int exibicao_final(TEXTO *txt)
{
    TEXTO *aux;
    int linha = 6;
    int i= 0;
    if (empty(txt->next))
        return 0;
    aux = txt->next;

    do
    {
        exibir(&(aux->linha));
        //printf("\n");
        i++;
        aux = aux->next;
    }
    while (aux->linha.n != -10);
    return 1;
}

//se minha linha não for vazia, e pego todos os caracter da linha através do i e imprimo ele no meu arquivo de destino
int salvar_linha(LINHA *linha, FILE* destino)
{
    char caracter;
    int i;

    if (!vazia(linha))
    {
        for (i = 0; i <= linha->n; i++)
        {
            caracter = linha->caracter[i];
            fputc(caracter, destino);
        }
        return 1;
    }

    fclose(destino);
    return 0;
}

#endif
