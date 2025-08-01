#include "BrunoCarvalhoTela.h"
#include "BrunoCarvalhoFuncoes.h"
#include "BrunoCarvalhoTeclas.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include<conio.h>
#include<windows.h>
#include<locale.h>
#define TAM 86

void main()
{
    TEXTO *txt;
    TEXTO *aux;
    TEXTO *ajuda;

    int key, comando;
    FILE* destino;

    int telaAjuda = 0;  //quando a tecla ESC for apertada (telaAjuda = 1 -> volta para a tela do editor | telaAjuda = 0 -> encerra o programa).
    int saida = 0; //quando a tecla ESC for apertada e telaAjuda = 0 -> saida = 1, saindo do laço e encerrando o programa.
    int contLinha = 6; //posicao inicial da linha onde o cursor deve estar posicionado em relação ao desenho de interface que foi feito.
    int contColuna = 12; //posicao inicial da coluna onde o cursor deve estar posicionado em relação ao desenho de interface que foi feito.
    int contPosicao = 0; //posicao que o caracter vai ser inserido na minha linha (lista estatica).
    int linhaAtual = 0; //como o nome ja diz, guarda a linha atual (onde o usuário está alterando / onde o cursor está localizado)
    int qtdLinhas = 0; //quantidade de linhas do meu código
    int modoInsert = 0; //quando volto de uma tela de ajuda, posiciono o cursor na linhaAposESC


    HWND hwnd = GetConsoleWindow();
    ShowWindow(hwnd, SW_MAXIMIZE); //Abrir o prompt em tela cheia
    layout();
    inicializar(&txt);

    criar_nova_linha_no_fim(&txt);
    aux = txt->next;
    inserir_posicao(&(aux->linha), '\n', 0); //inicializando o meu texto

    do
    {
        fflush(stdin);
        key = _getch();

        if (key == 27) //ESC
        {
            if(telaAjuda == 1)
            {
                comandoESC(&aux, &txt, &linhaAtual, &qtdLinhas, &telaAjuda);
            }
            else
            {
                saida = 1;
            }

        }
        else if(key == 13) //ENTER
        {
            comandoEnter(&aux, &txt, &linhaAtual, &qtdLinhas, &contLinha, &contColuna, &contPosicao);

        }
        else if(key == 8) // BACKSPACE
        {
            comandoBackspace(&aux, &txt, &ajuda, &linhaAtual, &contLinha, &contColuna, &contPosicao);
        }

        else if (key == 0 || key == 224)
        {

            key = _getch(); // Captura o segundo byte da tecla (para teclas especiais)

            switch (key)
            {

            case 59: // F1

                comando = comandoF1();
                telaAjuda = 1;

                break;

            case 60: // F2

                salvar_texto(txt, destino);

                break;

            case 68: // F10

                limpar_txt(&txt);
                criar_nova_linha_no_fim(&txt);
                aux = txt->next;
                comando = comandoF10(txt, &qtdLinhas);
                setlocale(LC_ALL, "C");
                system("cls");
                layout();
                exibir_todas_linhas(txt);

                break;

            case 71: //HOME

                comandoHome(&linhaAtual, &contColuna, &contPosicao);

                break;

            case 72: // SETA PRA CIMA

                setaCima(&aux, &linhaAtual, &contLinha, &contColuna, &contPosicao);

                break;

            case 73: //PAGE UP

                pgUp(&aux, &txt, &linhaAtual, &qtdLinhas, &contLinha, &contColuna, &contPosicao);

                break;

            case 75: // SETA PRA ESQUERDA

                setaEsquerda(&aux, &contLinha, &contColuna, &contPosicao);

                break;

            case 77: // SETA PRA DIREITA

                setaDireita(&aux, &contLinha, &contColuna, &contPosicao);
                break;

            case 79: //END

                comandoEnd(&aux, &linhaAtual, &contColuna, &contPosicao);

                break;

            case 80: // SETA PRA BAIXO

                setaBaixo(&aux, &linhaAtual, &qtdLinhas, &contLinha, &contColuna, &contPosicao);

                break;

            case 81: //PAGE DOWN

                pgDn(&aux, &txt, &linhaAtual, &qtdLinhas, &contLinha, &contColuna, &contPosicao);

                break;

            case 82: // INSERT

                if(modoInsert == 0)
                    modoInsert = 1;
                else
                    modoInsert = 0;

                break;

            case 83: // DELETE

                comandoDelete(&aux, &txt, &contPosicao);

                break;


            case 134: // F12

                comando = comandoF12();
                telaAjuda = 1;

                break;

            }
        }

        else
        {
            if(modoInsert == 0)
            {
                inserir_normal(&aux, &txt, &linhaAtual, &qtdLinhas, &contLinha, &contColuna, &contPosicao, key);
            }
            else if(modoInsert == 1)
            {
                inserir_insert(&aux, &txt, &linhaAtual, &qtdLinhas, &contLinha, &contColuna, &contPosicao, key);
            }

        }

    }
    while(saida != 1);


    //coloca o cursor mais pra baixo,  assim a mensagem de retorno do fim do programa
    //nao sobreescreve o box
    linhaCol(75, 1);

    //caso queira exibir o texto e alguma informações adicionais

    printf("Texto Completo: ");
    printf("\n");
    exibicao_final(txt);
//    printf("\n\n QUANTIDADE LINHAS: %d", qtdLinhas+1);
//    printf("\n LINHA ATUAL: %d", linhaAtual);
//    printf("\n\nPOSICAO %d\n\n", contPosicao);



}

