#ifndef BrunocarvalhoTela_H
#define BrunocarvalhoTela_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include<conio.h>
#include<windows.h>
#include<locale.h>
#define TAM 86

//uso de funções da API do Windows (Console API) para definir a posição do cursor no console.
//GetStdHandle(STD_OUTPUT_HANDLE): Obtém o identificador do manipulador de saída padrão do console.
//SetConsoleCursorPosition(handle, (COORD){col-1, lin-1});: Define a posição do cursor para a linha lin e a coluna col no console.

void linhaCol(int lin, int col)
{
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), (COORD)
    {
        col-1, lin-1
    });
}

//fazendo pesquisas na internet, encontrei maneiras de desenhar um box na tela, usando o posicionamento de cursor.
void box(int lin1, int col1, int lin2, int col2)
{
    int i, tamlin, tamcol;

    //acha o tamanho do box
    tamlin = lin2 - lin1;
    tamcol = col2 - col1;

    //monta o box
    for(i = col1; i<= col2; i++)
    {
        linhaCol(lin1, i);
        printf("%c", 196);
        linhaCol(lin2, i);
        printf("%c", 196);
    }

    for(i=lin1; i<=lin2; i++)
    {
        linhaCol(i, col1);
        printf("%c", 179);
        linhaCol(i, col2);
        printf("%c", 179);
    }

    //posições dos cantos
    linhaCol(lin1, col1);
    printf("%c", 218);
    linhaCol(lin1, col2);
    printf("%c", 191);
    linhaCol(lin2, col1);
    printf("%c", 192);
    linhaCol(lin2, col2);
    printf("%c", 217);
}

//desenha o layout do editor na tela
void layout()
{
    int i;

    linhaCol(1, 45);
    printf("ED2 - EDITOR DE TEXTO");

    system("color E0");
    box(2, 10, 4, 20);
    linhaCol(3, 12);
    printf("Arquivo");

    box(2, 21, 4, 30);
    linhaCol(3, 23);
    printf("Salvar");

    box(2, 31, 4, 40);
    linhaCol(3, 33);
    printf("Editar");

    box(2, 41, 4, 50);
    linhaCol(3, 43);
    printf("Layout");

    box(2, 51, 4, 60);
    linhaCol(3, 53);
    printf("Exibir");

    box(2, 61, 4, 69);
    linhaCol(3, 63);
    printf("Ajuda");

    box(2, 70, 4, 80);
    linhaCol(3, 72);
    setlocale(LC_ALL, "Portuguese");
    printf("Revisão");
    setlocale(LC_ALL, "C");

    linhaCol(3, 88);
    printf("IFSP - 2023");


    box(5, 10, 60, 100);
    linhaCol(6, 12);

}

#endif
