#ifndef BrunocarvalhoTeclas_H
#define BrunocarvalhoTeclas_H

#include "BrunoCarvalhoFuncoes.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include<conio.h>
#include<windows.h>
#include<locale.h>
#define TAM 86

//abro um arquivo de destino para quando apertar F2 salvar no mesmo. Se minha lista não estiver vazia
//eu pego a primeira linha do meu texto, salvo essa linha e vou pegando as próximas linhas. Ao final de tudo fecho o arquivo.
int salvar_texto(TEXTO *txt, FILE* destino)
{
    TEXTO *aux;
    int linha = 6;
    int i = 0;

    destino = fopen("BrunoCarvalho_texto.txt", "w");

    if (empty(txt->next))
        return 0;
    aux = txt->next;

    do
    {
        salvar_linha(&(aux->linha), destino);
        i++;
        aux = aux->next;
    }
    while (aux->linha.n != -10);

    fclose(destino);
    return 1;
}

//só abro o arquivo e imprimo na tela
int comandoF1()
{
    setlocale(LC_ALL, "Portuguese");
    char linha[50];
    FILE* ajuda;

    ajuda = fopen("BrunoCarvalho_ajuda.txt", "r");


    system("color 0E");
    system("cls");
    if (ajuda == NULL)
    {
        printf("Erro ao abrir o arquivo. Certifique-se de que ele existe.\n");
        return 1;
    }

    else
    {
        while (fgets(linha, sizeof(linha), ajuda) != NULL)
        {
            printf("%s", linha);
        }
    }

    fclose(ajuda);
    linhaCol(45, 1);
    return 0;
}

//faço a leitura do nome do arquivo que o usuario deseja abrir e então guardo ele na lista dinâmica
//e imprimo o mesmo na tela
int comandoF10(TEXTO * txt, int *qtdLinhas)
{
    FILE* info;
    char arquivo[50];
    char caracter;

    TEXTO * aux;
    *qtdLinhas = 0;
    aux = txt->next;

    system("color 0E");
    system("cls");
    linhaCol(2, 2);
    printf("----------------- Abrir arquivo salvo no computador -----------------");
    box(4, 2, 6, 70);
    linhaCol(5, 3);
    setlocale(LC_ALL, "Portuguese");
    printf("Digite o nome do arquivo que deseja abrir: ");
    scanf("%[^\n]s", arquivo);
    setlocale(LC_ALL, "C");


    strcat(arquivo, ".txt");
    info = fopen(arquivo, "r");

    if(info == NULL)
    {
        printf("NAO FOI POSSIVEL ABRIR ESSE ARQUIVO");
        return 1;
    }

    else
    {

        caracter = fgetc(info);


        while(caracter != EOF)
        {
            if(caracter == '\n')
            {
                inserir_fim(&(aux->linha), caracter);
                criar_nova_linha_no_fim(&txt);
                aux = aux->next;
                (*qtdLinhas)++;
            }
            else
            {
                if(aux->linha.n == 84 && caracter != '\n')
                {
                    inserir_fim(&(aux->linha), '\n');
                    criar_nova_linha_no_fim(&txt);
                    aux = aux->next;
                    (*qtdLinhas)++;
                }
                inserir_fim(&(aux->linha), caracter);
            }
            caracter = fgetc(info);

        }

        fclose(info);

        return 0;
    }
}

//só abro o arquivo e imprimo na tela
int comandoF12()
{
    setlocale(LC_ALL, "Portuguese");
    char linha[50];
    FILE* info;

    info = fopen("BrunoCarvalho_dadosAluno.txt", "r");

    system("color 0E");
    system("cls");
    if (info == NULL)
    {
        printf("Erro ao abrir o arquivo. Certifique-se de que ele existe.\n");
        return 1;
    }

    else
    {
        while (fgets(linha, sizeof(linha), info) != NULL)
        {
            printf("%s", linha);
        }
    }

    fclose(info);
    linhaCol(10, 1);
    return 0;
}

//consulto se minha tela de ajuda = 1, se for o ESC fecha a tela e volta ao editor, caso contrário encerra o programa
void comandoESC(TEXTO ** aux, TEXTO ** txt, int *linhaAtual, int *qtdLinhas, int *telaAjuda)
{
    setlocale(LC_ALL, "C");
    system("cls");
    layout();
    *telaAjuda = 0;

    *aux = (*txt)->next;
    exibir_todas_linhas(*txt);
    *linhaAtual = *qtdLinhas;

}

//limpa todas as minhas linhas enquanto a lista for diferente de vazia
void limpar_txt(TEXTO **txt)
{
    while(!empty(*txt))
    {
        remove_ultima_linha(txt);
    }
}

//quando meu insert estiver desligado - se eu estiver na última posição da minha linha
// eu aumento a minha linha atual, a quantidade de linhas, vou para o próximo nó e começo a inserir a partir da primeira posição do vetor de char
//se minha linha ainda tiver espaço eu apenas insiro na próxima posição. Ao final, exibo todas as linhas. Sempre movendo o cursor de acordo com a necessidade.
void inserir_normal(TEXTO **aux, TEXTO **txt,int *linhaAtual, int *qtdLinhas, int *contLinha, int *contColuna, int *contPosicao, char key)
{
    if(*contPosicao >= 86 || (*aux)->linha.n >= TAM - 1)
    {
        (*linhaAtual)++;
        criar_nova_linha_no_meio(&(*txt),*linhaAtual);
        (*qtdLinhas)++;
        (*contLinha)++;
        linhaCol(*contLinha, 12);
        *aux = (*aux)->next;
        inserir_posicao(&((*aux)->linha), '\n', 0);
        *contPosicao=0;
        *contColuna=12;
        system("cls");
        layout();
    }

    inserir_posicao(&((*aux)->linha), key, *contPosicao);
    (*contPosicao)++;
    exibir_todas_linhas(*txt);
    (*contColuna)++;
    linhaCol(*contLinha, *contColuna);
}

//não tem muitas diferenças da inserção normal, eu apenas sobreescrevo um caracter de minha posição estiver em um local que já tenha um valor armazenado
void inserir_insert(TEXTO **aux, TEXTO **txt,int *linhaAtual, int *qtdLinhas, int *contLinha, int *contColuna, int *contPosicao, char key)
{
    if(*contPosicao <= (*aux)->linha.n-1)
    {
        (*aux)->linha.caracter[*contPosicao] = key;
        exibir_todas_linhas(*txt);
    }

    else
    {
        if(*contPosicao >= 86 || (*aux)->linha.n >= TAM - 1)
        {
            (*linhaAtual)++;
            criar_nova_linha_no_meio(&(*txt), *linhaAtual);
            (*qtdLinhas)++;
            (*contLinha)++;
            *aux = (*aux)->next;
            inserir_posicao(&((*aux)->linha), '\n', 0);
            linhaCol(*contLinha, 12);
            *contPosicao=0;
            *contColuna=12;
        }

        inserir_posicao(&((*aux)->linha), key, *contPosicao);
        (*contPosicao)++;

        exibir_todas_linhas(*txt);
        (*contColuna)++;
        linhaCol(*contLinha, *contColuna);

    }
}

//movo o cursor até a minha primeira linha se tiver menos de 25 linhas acima da linha atual, ou  25 linhas pra cima se tiver mais.
//fazendo o mesmo com a estrutura. Movendo de acordo com a quantidade de linhas puladas. Se a linha que dei o pgUp tiver mais posições
//que a linha em que parei, vou a última posição da linha. Caso contrário movo para a posição relativa.
void pgUp(TEXTO ** aux, TEXTO ** txt, int *linhaAtual, int *qtdLinhas, int *contLinha, int *contColuna, int *contPosicao)
{
    int j;

    if(*linhaAtual > 25)
    {
        *contLinha = (*contLinha) - 25;
        *linhaAtual = (*linhaAtual) - 25;
        j=0;

        while(j < 25)
        {
            *aux = (*aux)->back;
            j++;
        }

    }
    else
    {
        *contLinha = 6;
        *aux = (*txt)->next;
        *linhaAtual = 0;

    }

    if(*contPosicao < (*aux)->linha.n)
    {
        linhaCol(*contLinha, *contColuna);
    }
    else
    {
        *contPosicao = (*aux)->linha.n;
        *contColuna = (*aux)->linha.n+12;
        linhaCol(*contLinha, (*aux)->linha.n+1);
    }
}

//mesmo esquema do pgUp
void pgDn(TEXTO ** aux, TEXTO ** txt, int *linhaAtual, int *qtdLinhas, int *contLinha, int *contColuna, int *contPosicao)
{
    int j = 0;

    if(((*linhaAtual)+25) < *qtdLinhas)
    {
        *contLinha = (*contLinha) + 25;
        *linhaAtual = (*linhaAtual) + 25;
        j=0;

        while(j < 25)
        {
            *aux = (*aux)->next;
            j++;
        }

    }
    else
    {
        *contLinha = (*qtdLinhas) + 6;
        *aux = (*txt)->back;
        *linhaAtual = *qtdLinhas;

    }

    if(*contPosicao < (*aux)->linha.n)
    {
        linhaCol(*contLinha, *contColuna);
    }
    else
    {
        *contPosicao = (*aux)->linha.n;
        *contColuna = (*aux)->linha.n+12;
        linhaCol(*contLinha, (*aux)->linha.n+1);
    }
}

//as setas são básicas, não tem muito o que falar
void setaCima(TEXTO ** aux, int *linhaAtual, int *contLinha, int *contColuna, int *contPosicao)
{
    if(*linhaAtual > 0)
    {
        *aux = (*aux)->back;
        (*linhaAtual)--;
        (*contLinha)--;
        if(*contPosicao < (*aux)->linha.n)
        {
            linhaCol(*contLinha, *contColuna);
        }
        else
        {

            *contPosicao = (*aux)->linha.n;
            *contColuna = (*aux)->linha.n+11;
            linhaCol(*contLinha, (*aux)->linha.n-1);
        }
    }
}

void setaBaixo(TEXTO ** aux, int *linhaAtual, int *qtdLinhas, int *contLinha, int *contColuna, int *contPosicao)
{
    if(*qtdLinhas > *linhaAtual)
    {
        *aux = (*aux)->next;
        (*linhaAtual)++;
        (*contLinha)++;
        if(*contPosicao < (*aux)->linha.n)
        {
            linhaCol(*contLinha, *contColuna);
        }
        else
        {
            if((*aux)->linha.caracter[(*aux)->linha.n] == '\n')
            {
                *contPosicao = (*aux)->linha.n;
            }
            else
            {
                *contPosicao = (*aux)->linha.n+1;
            }
            *contColuna = (*aux)->linha.n+12;
            linhaCol(*contLinha,(*aux)->linha.n);
        }
    }

}

void setaDireita(TEXTO ** aux, int *contLinha, int *contColuna, int *contPosicao)
{
    if(*contPosicao <= (*aux)->linha.n-1)
    {
        (*contPosicao)++;
        (*contColuna)++;
        linhaCol(*contLinha, *contColuna);
    }
}

void setaEsquerda(TEXTO ** aux, int *contLinha, int *contColuna, int *contPosicao)
{
    if(*contColuna > 12)
    {
        (*contPosicao)--;
        (*contColuna)--;
        linhaCol(*contLinha, *contColuna);
    }

}

//movo o cursor e minha posição ao primeiro lugar da linha
void comandoHome(int *linhaAtual, int *contColuna, int *contPosicao)
{
    *contColuna = 12;
    linhaCol(*linhaAtual, *contColuna);
    *contPosicao = 0;
}

//movo o cursor e minha posição ao último lugar da linha
void comandoEnd(TEXTO ** aux, int *linhaAtual, int *contColuna, int *contPosicao)
{
    int i=0;

    while((*aux)->linha.caracter[i] != '\n')
        i++;

    *contColuna = (12 + i);
    linhaCol(*linhaAtual, *contColuna);
    *contPosicao = i;
}

//removo o elemento a frente do meu cursor/ da minha posição atual na estrutura
void comandoDelete(TEXTO ** aux, TEXTO ** txt, int * contPosicao)
{
    remover_posicao(&((*aux)->linha), *contPosicao);
    system("cls");
    layout();
    exibir_todas_linhas(*txt);
}

//removo o elemento atrás do meu cursor/ da minha posição atual na estrutura
void comandoBackspace(TEXTO **aux, TEXTO **txt, TEXTO ** ajuda, int *linhaAtual, int *contLinha, int *contColuna, int *contPosicao)
{
    if(*contLinha > 6 || *contColuna > 12)
    {
        if(*contLinha > 6 && *contColuna <= 12)
        {
            *ajuda = (*aux)->back;
            remove_linha_meio(&(*txt), *linhaAtual);
            *aux = *ajuda;
            *contPosicao = (*aux)->linha.n-1;
            system("cls");
            layout();
            (*linhaAtual)--;
            exibir_todas_linhas(*txt);
            (*contLinha)--;
            *contColuna = 12 + (*contPosicao);
            linhaCol(*contLinha, *contColuna);
        }
        else
        {
            (*contPosicao)--;
            remover_posicao(&((*aux)->linha), *contPosicao);
            system("cls");
            layout();
            (*contColuna)--;
            exibir_todas_linhas(*txt);
            linhaCol(*contLinha, *contColuna);
        }
    }

}

//quebra de linhas jogando o que estiver na frente para a linha de baixo, ou apenas criando uma linha nova vazia
void comandoEnter(TEXTO **aux, TEXTO **txt,int *linhaAtual, int *qtdLinhas, int *contLinha, int *contColuna, int *contPosicao)
{
    int i, j;

    i = 0;
    j = 0;
    (*contPosicao)++;

    if(*linhaAtual == *qtdLinhas)
    {
        criar_nova_linha_no_fim(&(*txt));

    }
    else
    {
        criar_nova_linha_no_meio(&(*txt),(*linhaAtual)+1);
    }

    if((*contPosicao)-1 < (*aux)->linha.n)
    {
        i = (*aux)->linha.n+1-(*contPosicao);
        remover_fim(&((*aux)->linha));
        j = 1;
    }

    (*qtdLinhas)++;
    (*contLinha)++;
    *aux = (*aux)->next;
    inserir_posicao(&((*aux)->linha), '\n', 0);
    for(; i>0; i--)
    {
        inserir_posicao(&((*aux)->linha), remover_fim(&((*aux)->back->linha)), 0);
    }

    if(j != 0)
    {
        inserir_posicao(&((*aux)->back->linha), '\n', (*aux)->back->linha.n+1);
    }

    *contPosicao=0;
    *contColuna=12;
    (*linhaAtual)++;
    system("cls");
    layout();
    exibir_todas_linhas(*txt);
    linhaCol(*contLinha, 12);

}
#endif
