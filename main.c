#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "tabuleiro.h"

int main() 
{
    Jogo t;
    Jogo jogoInicial;
    Historico historico;
    historico.topo = 0;

    char comando[100]; // string do ficheiro
    int jogo = 1;

    printf("nome do ficheiro do tabuleiro: ");
    if (scanf("%s", comando) == 0) return 1;

    if (!load(comando, &jogoInicial)) {
        printf("erro ao carregar\n");
        return 1;
    }

    if (!load(comando, &t)) {
        printf("erro ao carregar\n");
        return 1;
    }

    while (jogo) {
        show(&t);
        printf("comando> ");
        if(scanf("%s", comando) == 0) return 1;

        if (strcmp(comando, "s") == 0) jogo = 0; // para o jogo

        else if (comando[0] == 'g') {
             if (sscanf(comando + 1, "%s", comando) == 1) {
                if (save(comando, &t)) {
                       printf("jogo gravado em %s\n", comando);
                } else {
                    printf("erro ao gravar\n");
                }
             } else {
                 printf("ficheiro não especificado\n");
             }
             }
        else if (comando[0] == 'l') {
             if (sscanf(comando + 1, "%s", comando) == 1) {
                if (load(comando, &t)) {
                    printf("jogo carregado de %s\n", comando);
                } else {
                    printf("erro ao carregar\n");
                }
             } else {
                printf("ficheiro não especificado\n");
             }
             }

       else if (comando[0] == 'b' || comando[0] == 'r') { //comandos para pintar e riscar 
            char letra;
            int linha;
            if (sscanf(comando + 1, " %c%d", &letra, &linha) == 2) 
            {
                int col = letra - 'a';// assci para numero
                int lin = linha - 1;
                if (lin >= 0 && lin < t.linhas && col >= 0 && col < t.colunas) // se estiver dentro dos paramentros do tabuleiro 
                {
                    guardarEstado(&historico, &t);
                    if (comando[0] == 'b') pinta(&t, lin, col);
                    else risca(&t, lin, col);
                } 
                else 
                {
                    printf("coordenada inválida\n");
                }
            } 
            else 
            {
                printf("formato inválido\n");
            }
        } 
        else if (strcmp(comando, "d") == 0) {
            if (!desfazer(&historico, &t)) {
                printf("Nada para desfazer\n");
            }
        }
        else if (strcmp(comando, "v") == 0)
	{
               verifica_restricoes(&t);
	       if (!caminho_branco(&t)) {
                   printf("Restrição violada: casas brancas não estão todas ligadas!\n");
               }
        }
	else if (strcmp(comando, "a") == 0) 	
	{
	    guardarEstado (&historico, &t);
	    ajudar(&t);
	}
	else if (strcmp (comando, "A") == 0)
	{
	   guardarEstado(&historico, &t);
	   aplicarRegras(&t);
	}

	else if (strcmp(comando, "R") == 0) {

	   resolveTabuleiro(&t);
	}
        else if (strcmp (comando, "J") == 0)
        {
           casasEspeciais (&t);
        }

        else 
        {
            printf("comando desconhecido\n");
        }
    }

    return 0;
}
