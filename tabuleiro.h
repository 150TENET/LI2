#include <stdbool.h>
#ifndef TABULEIRO_H
#define TABULEIRO_H

typedef struct {
    int linhas;
    int colunas;
    char matriz[26][26];
} Jogo;

typedef struct {
   Jogo estados[100];
   int topo;
} Historico;

int load(const char *ficheiro, Jogo *t);
int save(const char *ficheiro, const Jogo *t);
void show(const Jogo *t); 
int pinta(Jogo *t, int linha, int coluna);// b
int risca(Jogo *t, int linha, int coluna); // r
void guardarEstado(Historico *h, Jogo *t);// g
int desfazer(Historico *h, Jogo *t); // d
int verifica_restricoes(Jogo *t); // v
int caminho_branco(Jogo *t); 
int ajudar(Jogo *t);// a
void aplicarRegras(Jogo*t); // A
//void copiar_jogo(Jogo *orig, Jogo *dest);
bool verificaMinusculas(Jogo *t);
bool resolveTabuleiro (Jogo *t); //R
void casasEspeciais (Jogo *t);
int contar_maiusculas_linha_coluna (Jogo *t, int i, int j);

#endif

