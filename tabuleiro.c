#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>
#include "tabuleiro.h"

int load(const char *ficheiro, Jogo *t) 
{
    FILE *fp = fopen(ficheiro, "r"); //abre o ficheiro
    if (!fp) return 0;

    fscanf(fp, "%d %d\n", &t->linhas, &t->colunas);
    for (int i = 0; i < t->linhas; i++)
    {
        fgets(t->matriz[i], 26, fp);
        t->matriz[i][strcspn(t->matriz[i], "\n")] = '\0'; // remover newline
    }

    fclose(fp);
    return 1;
}

int save(const char *ficheiro, const Jogo *t) 
{
    FILE *fp = fopen(ficheiro, "w");
    if (!fp) return 0;

    fprintf(fp, "%d %d\n", t->linhas, t->colunas);
    for (int i = 0; i < t->linhas; i++) {
        fprintf(fp, "%s\n", t->matriz[i]);
    }

    fclose(fp);
    return 1;
}

void show(const Jogo *t) 
{
    printf("  ");
    for (int c = 0; c < t->colunas; c++) printf(" %c", 'a' + c);// mete as coordenadas a volta do tabuleiro
    printf("\n");

    for (int i = 0; i < t->linhas; i++)
    {
        printf("%d ", i + 1); // mete as coordenadas a volta do tabuleiro
        for (int j = 0; j < t->colunas; j++)
	{
            printf(" %c", t->matriz[i][j]); // imprime os caracteres
        }
        printf("\n");
    }
}

int pinta(Jogo *t, int linha, int coluna) 
{
    char *c = &t->matriz[linha][coluna];
    if (*c >= 'a' && *c <= 'z')
    {
        *c = toupper(*c); // mete o caracter em maiuscula
        return 1;
    }
    return 0;
}

int risca(Jogo *t, int linha, int coluna) 
{
    char *c = &t->matriz[linha][coluna];
    if (*c >= 'A' && *c <= 'Z') {
        return 0;  // Já está pintada, não pode riscar
    }
    if (*c == '#') {
        return 0;  // Já está riscada, não volta a riscar
    }
    *c = '#'; // substitui o caracter
    return 1;
}

void guardarEstado(Historico *h, Jogo *t) {
    if(h->topo < 100) {
       h->estados[h->topo++] = *t;
    }
}

int desfazer(Historico *h, Jogo *t) {
    if(h-> topo > 0) {
       *t = h->estados[--h->topo];
    return 1;
    }
 return 0;
}

//----------------funçoes auxiliares

bool compareTabuleiro (Jogo *t1, Jogo *t2) //compara 2 tabuleiros
{
    if (t1->linhas != t2->linhas || t1->colunas != t2->colunas) //se um for maior q o outro retorna falso
    {
        return false;
    }
    int i;
    int j;
    for (i = 0; i < t1->linhas; i++) 
    {
        for (j = 0; j < t1->colunas; j++) 
        {
            if (t1->matriz[i][j] != t2->matriz[i][j])  //se alguma letra for diferente
            {
                return false;
            }
        }
    }
    return true; 
}

int letras_iguais(char a, char b) //compara 2 letras
{
    return tolower(a) == tolower(b);
}


void casasEspeciais(Jogo *t) // funçao para identificar as casas isoladas nas linhas e colunas 
{
    int i;
    int j;
    int x;

    for (i = 0; i < t->linhas; i++) 
    {
        for (j = 0; j < t->colunas; j++) 
        {
            char c = tolower(t->matriz[i][j]);

            // ignora casas que nao sejam letras
            if (!isalpha(c)) j++;

            int countLinha = 0;
            int countColuna = 0;

            // conta letras na linha i
            for (x = 0; x < t->colunas; x++) 
            {
                if (tolower(t->matriz[i][x]) == c) countLinha++;
            }

            // conta letras na coluna j
            for (x = 0; x < t->linhas; x++) 
            {
                if (tolower(t->matriz[x][j]) == c) countColuna++;
            }

            // se apenas aparece uma vez, pinta
            if (countLinha == 1 && countColuna == 1) 
            {
                pinta(t, i, j);
            }
        }
    }
}

bool verificaMinusculas(Jogo *t) // se houver alguma minuscula, o jogo ainda n esta resolvido 
{
    for (int i = 0; i < t->linhas; i++) 
    {
        for (int j = 0; j < t->colunas; j++) 
        {
            if (islower(t->matriz[i][j])) 
            {
                return false;
            }
        }
    }
    return true;
}

int contar_maiusculas_linha_coluna(Jogo *jogo, int i, int j) // conta o nº de maiusculas de uma letra nas sua linha e coluna 
{
    char letra = jogo->matriz[i][j];

    int count = 0;

    // Percorrer a linha
    for (int col = 0; col < jogo->colunas; col++) 
    {
        if (col != j && jogo->matriz[i][col] == letra &&
            isupper(jogo->matriz[i][col])) 
        {
            count++;
        }
    }

    // Percorrer a coluna
    for (int lin = 0; lin < jogo->linhas; lin++)  
    {
        if (lin != i && jogo->matriz[lin][j] == letra &&
            isupper(jogo->matriz[lin][j])) 
        {
            count++;
        }
    }

    return count;
}

//----------------funçoes principais

int verifica_restricoes (Jogo *t) 
{
    int ok = 1; // Variável que verifica se todas as restrições são respeitadas

    // Verifica as restrições das casas riscadas
    for (int i = 0; i < t->linhas; i++)
    {
       for (int j = 0; j < t->colunas; j++)
       {
          if(t->matriz[i][j] == '#'){ // Se encontra uma casa riscada
             // Variações para cima, baixo, esquerda, direita
             int dx[] = {-1, 1, 0, 0};
             int dy[] = {0, 0, -1, 1};
             // Verifica todos os caminhos ortogonais
             for (int l = 0; l < 4; l++) {
                int ni = i + dx[l], nj = j + dy[l]; // Coordenadas do vizinho
                if (ni >= 0 && ni < t->linhas && nj >= 0 && nj < t->colunas) {
                     char vizinha = t ->matriz[ni][nj];
                     if (!(vizinha >= 'A' && vizinha <= 'Z')){ // Se o vizinho não for uma letra maiúscula
                            printf("Erro: casa (%d,%c) riscada tem vizinho não branco em (%d,%c)\n", i+1, j+'a', ni+1, nj+'a');
                            ok = 0;
			    return 0; // Marca que houve erro
                     }
                }
             }
          }
       }
    }

    // Verifica se há letras brancas repetidas em linhas ou colunas
    for (int i = 0; i < t->linhas; i++) 
    {
        for (int j = 0; j < t->colunas; j++) {
            char c = t->matriz[i][j];
            if (c >= 'A' && c <= 'Z') { // Se a casa atual é branca (maiúscula)
                // Verifica repetição na mesma linha
                for (int k = j + 1; k < t->colunas; k++) {
                    if (t->matriz[i][k] == c) {
                        printf("Erro: letra %c repetida na linha %d\n", c, i+1);
			ok = 0;
			return 0;
                    }
                }
                // Verifica repetição na mesma coluna
                for (int k = i + 1; k < t->linhas; k++) {
                    if (t->matriz[k][j] == c) {
                        printf("Erro: letra %c repetida na coluna %c\n", c, j + 'a');
                        ok = 0;
			return 0;
                    }
                }
            }
        }
    }

    if (ok)
    { 
	printf("Nenhuma restrição violada\n");
	return 1;
    } // Se a variável ok chegar ao fim com o valor 1, quer dizer que não houve nenhuma restrição violada
    return 0;
}

void procuraCaminho(Jogo *t, int linAtual, int colAtual, bool matrizVisitado[t->linhas][t->colunas]) 
{
    if (linAtual < 0 || linAtual >= t->linhas || colAtual < 0 || colAtual >= t->colunas) return; // fora dos limites
    if (!isupper(t->matriz[linAtual][colAtual])) return; // não é casa branca, ou seja, ta em minusucula
    if (matrizVisitado[linAtual][colAtual]) return; // já visitado para nao entrar em loop

    matrizVisitado[linAtual][colAtual] = true; // marca a casa atual como matrizVisitado

    procuraCaminho(t, linAtual-1, colAtual, matrizVisitado); // cima
    procuraCaminho(t, linAtual+1, colAtual, matrizVisitado); // baixo
    procuraCaminho(t, linAtual, colAtual-1, matrizVisitado); // esquerda
    procuraCaminho(t, linAtual, colAtual+1, matrizVisitado); // direita
}

int caminho_branco(Jogo *t)
{
    bool visitado[t->linhas][t->colunas];
    int lin, col;
    int start_lin = -1, start_col = -1;

    // Inicializar visitado
    for (lin = 0; lin < t->linhas; lin++) {
        for (col = 0; col < t->colunas; col++) {
            visitado[lin][col] = false;
        }
    }

    // Encontrar primeira casa branca 
    for (lin = 0; lin < t->linhas; lin++) {
        for (col = 0; col < t->colunas; col++) {
            if (isupper(t->matriz[lin][col])) {
                if (start_lin == -1) {
                    start_lin = lin;
                    start_col = col;
                }
            }
        }
    }

    // Se não há casas brancas
    if (start_lin == -1) return true;

    // Fazer dfs
    procuraCaminho(t, start_lin, start_col, visitado);

    // Verificar se todas as casas brancas foram visitadas
    for (lin = 0; lin < t->linhas; lin++) {
        for (col = 0; col < t->colunas; col++) {
            if (isupper(t->matriz[lin][col]) && !visitado[lin][col])
                return 0;
        }
    }

    return 1;
}

int ajudar(Jogo *t) {
    int mudou = 0;
    int i, j, k;
    Jogo anterior = *t;
    if (verifica_restricoes(t) == 0) return 0;

    // 1. Riscar letras repetidas na mesma linha e coluna
    for (i = 0; i < t->linhas; i++) 
    {
        for (j = 0; j < t->colunas; j++) 
	{
            if (isupper(t->matriz[i][j])) 
	    {
                for (k = 0; k < t->colunas; k++) 
		{
                    if (k != j && letras_iguais(t->matriz[i][k], t->matriz[i][j]) && t->matriz[i][k] != '#') 
		    {
                        t->matriz[i][k] = '#';
                        mudou = 1;
                    }
                }
                for (k = 0; k < t->linhas; k++) 
		{
                    if (k != i && letras_iguais(t->matriz[k][j], t->matriz[i][j]) && t->matriz[k][j] != '#') 
		    {
                        t->matriz[k][j] = '#';
                        mudou = 1;
                    }
                }
            }
        }
    }

    // 2. Pintar casas vizinhas de casas riscadas
    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};
    for (i = 0; i < t->linhas; i++) 
    {
        for (j = 0; j < t->colunas; j++) 
	{
            if (t->matriz[i][j] == '#') 
	    {
                for (k = 0; k < 4; k++) 
		{
                    int ni = i + dx[k], nj = j + dy[k];
                    if (ni >= 0 && ni < t->linhas && nj >= 0 && nj < t->colunas) 
		    {
                        char *c = &t->matriz[ni][nj];
                        if (*c >= 'a' && *c <= 'z') 	
			{
                            *c = toupper(*c);
                            mudou = 1;
                        }
                    }
                }
            }
        }
    }
    if (compareTabuleiro (t, &anterior)) //true significa que não mudou
    {
	printf("Experimente riscar/pintar outras casas\n");
    }
    return mudou;

}

void aplicarRegras (Jogo *t)
{
     bool changed;
     do
     {
	changed = ajudar (t);
     }while(changed);
}



int ajudaResolve(Jogo *t) 
{
    int mudou = 0;
    int i, j, k;

    // 1. Riscar letras repetidas na mesma linha e coluna
    for (i = 0; i < t->linhas; i++) 
    {
        for (j = 0; j < t->colunas; j++) 
	{
            if (isupper(t->matriz[i][j])) 
	    {
                for (k = 0; k < t->colunas; k++) 
		{
                    if (k != j && letras_iguais(t->matriz[i][k], t->matriz[i][j]) && t->matriz[i][k] != '#') 
		    {
                        t->matriz[i][k] = '#';
                        mudou = 1;
                    }
                }
                for (k = 0; k < t->linhas; k++) 
		{
                    if (k != i && letras_iguais(t->matriz[k][j], t->matriz[i][j]) && t->matriz[k][j] != '#') 
		    {
                        t->matriz[k][j] = '#';
                        mudou = 1;
                    }
                }
            }
        }
    }

    // 2. Pintar casas vizinhas de casas riscadas
    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};
    for (i = 0; i < t->linhas; i++) 
    {
        for (j = 0; j < t->colunas; j++) 
	{
            if (t->matriz[i][j] == '#') 
	    {
                for (k = 0; k < 4; k++) 
		{
                    int ni = i + dx[k], nj = j + dy[k];
                    if (ni >= 0 && ni < t->linhas && nj >= 0 && nj < t->colunas) 
		    {
                        char *c = &t->matriz[ni][nj];
                        if (*c >= 'a' && *c <= 'z') 	
			{
                            *c = toupper(*c);
                            mudou = 1;
                        }
                    }
                }
            }
        }
    }
    
    // 3. Pintar letras que se isolariam se fossem riscadas
    for (i = 0; i < t->linhas; i++) 
    {
        for (j = 0; j < t->colunas; j++) 
	{
            if (t->matriz[i][j] >= 'a' && t->matriz[i][j] <= 'z') 
	    {
                int vizinhos_brancos = 0;
                for (k = 0; k < 4; k++) 
		{
                    int ni = i + dx[k], nj = j + dy[k];
                    if (ni >= 0 && ni < t->linhas && nj >= 0 && nj < t->colunas) 
		    {
                        if (isupper(t->matriz[ni][nj])) 
			{
                            vizinhos_brancos++;
                        }
                    }
                }
                if (vizinhos_brancos == 0) 
		{
                    if (contar_maiusculas_linha_coluna(t, i,j) > 1)j++;
		    if (j >= t->colunas)
		    {
			j = 0;
			i++;
		    }
		    t->matriz[i][j] = toupper(t->matriz[i][j]);
                    mudou = 1;
                }
            }
        }
    }
    return mudou;
}
    
void ajudaLoop(Jogo *jogo) {
    int alterou;
    do {
        alterou = ajudaResolve(jogo);
    } while (alterou);
}

bool resolveTabuleiro(Jogo *jogo) 
{
    casasEspeciais (jogo);
    ajudaLoop(jogo);

    if (!verifica_restricoes(jogo)) return false; // estado inválido
    if (verificaMinusculas(jogo)) return true;

    for (int i = 0; i < jogo->linhas; i++) 
    {
        for (int j = 0; j < jogo->colunas; j++) 
        {
            if (jogo->matriz[i][j] >= 'a' && jogo->matriz[i][j] <= 'z') 
            {
                // tentar branco
                Jogo *copia = malloc(sizeof(Jogo));
                if (!copia) return false;
                *copia = *jogo;

                pinta(copia, i, j); // pinta a casa atual
                if (resolveTabuleiro(copia)) 
                {
                    *jogo = *copia;
                    free(copia);
                    return true;
                }

                // tentar riscar
                *copia = *jogo;
                risca (copia, i , j);
                if (resolveTabuleiro(copia)) 
                {
                    *jogo = *copia;
                    free(copia);
                    return true;
                }

                free(copia);
                return false; // nenhuma opção funcionou
            }
        }
    }
    return false;
}

