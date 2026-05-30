#include <CUnit/Basic.h>
#include <stdio.h>
#include <string.h>
#include "tabuleiro.h"

// Teste para carregar o tabuleiro do ficheiro
void teste_carregar_tabuleiro() {
    FILE *f = fopen("teste_tabuleiro.txt", "w");
    fprintf(f, "2 3\nabc\ndef\n");
    fclose(f);

    Jogo t;
    CU_ASSERT(load("teste_tabuleiro.txt", &t) == 1);
    CU_ASSERT(t.linhas == 2);
    CU_ASSERT(t.colunas == 3);
    CU_ASSERT(t.matriz[0][0] == 'a');
    CU_ASSERT(t.matriz[0][1] == 'b');
    CU_ASSERT(t.matriz[1][2] == 'f');
}

// Testes para pintar e riscar
void teste_pinta_risca() {
    Jogo t = {3, 3, {
        {'a','b','c'},
        {'d','e','f'},
        {'g','h','i'}
    }};

    // Pintar de branco
    CU_ASSERT(pinta(&t, 0, 0) == 1);
    CU_ASSERT(t.matriz[0][0] == 'A');

    // Riscar uma casa
    CU_ASSERT(risca(&t, 1, 1) == 1);
    CU_ASSERT(t.matriz[1][1] == '#');

    // Não pintar uma casa já riscada
    CU_ASSERT(pinta(&t, 1, 1) == 0);

    // Não riscar uma casa já branca
    CU_ASSERT(risca(&t, 0, 0) == 0);
}

// Testes para guardar estado
void teste_guardar_estado() {
    Historico h;
    h.topo = 0;

    Jogo t = {
        .linhas = 2, .colunas = 3,
        .matriz = {
            {'a', 'b', 'c'},
            {'d', 'e', 'f'}
        }
    };

    guardarEstado(&h, &t);

    CU_ASSERT_EQUAL(h.topo, 1);
    CU_ASSERT_EQUAL(h.estados[0].linhas, 2);
    CU_ASSERT_EQUAL(h.estados[0].colunas, 3);
    CU_ASSERT_STRING_EQUAL(h.estados[0].matriz[0], "abc");
    CU_ASSERT_STRING_EQUAL(h.estados[0].matriz[1], "def");

    // Testar o limite (topo == 100)
    h.topo = 100;
    Jogo outro = {
        .linhas = 1, .colunas = 1,
        .matriz = { "X" }
    };

    guardarEstado(&h, &outro); // não deve alterar nada
    CU_ASSERT_EQUAL(h.topo, 100);
    CU_ASSERT_STRING_NOT_EQUAL(h.estados[99].matriz[0], "X"); // não escreveu por cima
}

void teste_verifica_restricoes() {
    Jogo t;

    // Teste 1: Nenhuma restrição violada
    t.linhas = 2;
    t.colunas = 2;
    strcpy(t.matriz[0], "A#");
    strcpy(t.matriz[1], "BA");
    CU_ASSERT_EQUAL(verifica_restricoes(&t), 1);

    // Teste 2: Casa riscada com vizinho não branco
    t.linhas = 2;
    t.colunas = 2;
    strcpy(t.matriz[0], "a#");
    strcpy(t.matriz[1], "BA");
    CU_ASSERT_EQUAL(verifica_restricoes(&t), 0);

    // Teste 3: Letra branca repetida na linha
    t.linhas = 1;
    t.colunas = 3;
    strcpy(t.matriz[0], "ABA");
    CU_ASSERT_EQUAL(verifica_restricoes(&t), 0);

    // Teste 4: Letra branca repetida na coluna
    t.linhas = 3;
    t.colunas = 1;
    strcpy(t.matriz[0], "A");
    strcpy(t.matriz[1], "A");
    strcpy(t.matriz[2], "B");
    CU_ASSERT_EQUAL(verifica_restricoes(&t), 0);

    // Teste 5: Válido com mistura de brancas e riscadas bem posicionadas
    t.linhas = 3;
    t.colunas = 3;
    strcpy(t.matriz[0], "A#C");
    strcpy(t.matriz[1], "BDA");
    strcpy(t.matriz[2], "#EF");
    CU_ASSERT_EQUAL(verifica_restricoes(&t), 1);
}


// Teste para desfazer um tabuleiro com histórico vazio
void teste_desfazer_vazio() {
   Historico h;
   h.topo = 0;
   Jogo t;

   CU_ASSERT(desfazer(&h, &t) == 0);
}

// Teste para desfazer um tabuleiro com apenas 1 estado
void teste_desfazer_estado() {
   Historico h;
   h.topo = 1;
   strcpy(h.estados[0].matriz[0], "abc");
   h.estados[0].linhas = 1;
   h.estados[0].colunas = 3;

   Jogo t;
   strcpy(t.matriz[0], "def");
   t.linhas = 1;
   t.colunas = 3;

   CU_ASSERT(desfazer (&h, &t) == 1);
   CU_ASSERT_STRING_EQUAL(t.matriz[0], "abc");
}

// Teste para desfazer um tabuleiro com mais estados
void teste_desfazer_estados() {
  Historico h;
  h.topo = 2;
  strcpy(h.estados[0].matriz[0], "abc");
  strcpy(h.estados[1].matriz[0], "def");
  h.estados[0].linhas = h.estados[1].linhas = 1;
  h.estados[0].colunas = h.estados[1].colunas = 3;

  Jogo t;
  strcpy(t.matriz[0], "ghi");
  t.linhas = 1;
  t.colunas = 3;

  CU_ASSERT(desfazer(&h, &t) == 1);
  CU_ASSERT_STRING_EQUAL(t.matriz[0], "def");
  CU_ASSERT(h.topo == 1);
}

void teste_caminho_branco() {
    Jogo t;

    // Teste: Tabuleiro vazio (sem casas brancas)
    t.linhas = 2;
    t.colunas = 2;
    strcpy(t.matriz[0], "ab");
    strcpy(t.matriz[1], "cd");
    CU_ASSERT(caminho_branco(&t) == 1);

    // Teste: Todas as casas brancas conectadas
    t.linhas = 2;
    t.colunas = 2;
    strcpy(t.matriz[0], "AB");
    strcpy(t.matriz[1], "BA");
    CU_ASSERT(caminho_branco(&t) == 1);

    // Teste: Casas brancas separadas (não conectadas)
    t.linhas = 3;
    t.colunas = 3;
    strcpy(t.matriz[0], "A..");
    strcpy(t.matriz[1], "..."); 
    strcpy(t.matriz[2], "..A");
    CU_ASSERT(caminho_branco(&t) == 0);

    // Teste: Só uma casa branca
    t.linhas = 1;
    t.colunas = 1;
    strcpy(t.matriz[0], "A");
    CU_ASSERT(caminho_branco(&t) == 1);

    // Teste: Casas conectadas em linha
    t.linhas = 1;
    t.colunas = 4;
    strcpy(t.matriz[0], "ABCA"); // A-B-C-A (todos juntos)
    CU_ASSERT(caminho_branco(&t) == 1);

    // Teste: Casa branca isolada por minúsculas
    t.linhas = 3;
    t.colunas = 3;
    strcpy(t.matriz[0], "A.b");
    strcpy(t.matriz[1], ".b.");
    strcpy(t.matriz[2], "b.A");
    CU_ASSERT(caminho_branco(&t) == 0);
}

void teste_ajudar() {
  Jogo t = {
    .linhas = 3, .colunas = 3,
    .matriz = {
      {'a', 'b', 'c'},
      {'A', 'x', 'f'},
      {'a', 'h', 'x'}
    }
  };
  CU_ASSERT_EQUAL(ajudar(&t), 1); // deve riscar 'A' repetidas
  CU_ASSERT_EQUAL(t.matriz[0][0], '#');
  CU_ASSERT_EQUAL(t.matriz[2][0], '#');
}

void teste_aplicar_regras() {
    Jogo t = {
        .linhas = 3, .colunas = 3,
        .matriz = {
            {'a', 'b', 'c'},
            {'A', 'x', 'f'},
            {'a', 'h', 'x'}
        }
    };

    aplicarRegras(&t);

    // Espera-se que os 'a' repetidos sejam riscados (#)
    CU_ASSERT_EQUAL(t.matriz[0][0], '#');
    CU_ASSERT_EQUAL(t.matriz[2][0], '#');
    CU_ASSERT_EQUAL(t.matriz[0][1], 'B');
    CU_ASSERT_EQUAL(t.matriz[2][1], 'H');
}

void teste_verifica_minusculas() {
    Jogo t;

    // Teste 1: Todas minúsculas
    t.linhas = 2;
    t.colunas = 2;
    strcpy(t.matriz[0], "ab");
    strcpy(t.matriz[1], "cd");
    CU_ASSERT_FALSE(verificaMinusculas(&t));

    // Teste 2: Uma maiúscula
    strcpy(t.matriz[0], "Ab");
    strcpy(t.matriz[1], "cd");
    CU_ASSERT_FALSE(verificaMinusculas(&t));

    // Teste 3: Todas maiúsculas
    strcpy(t.matriz[0], "AB");
    strcpy(t.matriz[1], "CD");
    CU_ASSERT_TRUE(verificaMinusculas(&t));

    // Teste 4: Com símbolos e brancas
    strcpy(t.matriz[0], "#A");
    strcpy(t.matriz[1], "BC");
    CU_ASSERT_TRUE(verificaMinusculas(&t));
}

void teste_casas_especiais() {
    Jogo t;

    // Teste 1: A letra 'c' só aparece uma vez na linha e coluna, deve ser pintada
    t.linhas = 2;
    t.colunas = 3;
    strcpy(t.matriz[0], "abc");
    strcpy(t.matriz[1], "def");

    casasEspeciais(&t);

    // Verificamos que todas as letras foram pintadas (maiúsculo)
    CU_ASSERT_EQUAL(t.matriz[0][0], 'A');
    CU_ASSERT_EQUAL(t.matriz[0][1], 'B');
    CU_ASSERT_EQUAL(t.matriz[0][2], 'C');
    CU_ASSERT_EQUAL(t.matriz[1][0], 'D');
    CU_ASSERT_EQUAL(t.matriz[1][1], 'E');
    CU_ASSERT_EQUAL(t.matriz[1][2], 'F');

    // Teste 2: A letra 'e' aparece duas vezes (linha e coluna), não deve pintar
    t.linhas = 2;
    t.colunas = 2;
    strcpy(t.matriz[0], "ae");
    strcpy(t.matriz[1], "ee");

    casasEspeciais(&t);

    CU_ASSERT_EQUAL(t.matriz[0][1], 'e');
    CU_ASSERT_EQUAL(t.matriz[1][0], 'e');
    CU_ASSERT_EQUAL(t.matriz[1][1], 'e');

    // Teste 3: Casas riscadas devem ser ignoradas
    t.linhas = 2;
    t.colunas = 2;
    strcpy(t.matriz[0], "a#");
    strcpy(t.matriz[1], "b#");

    casasEspeciais(&t);

    CU_ASSERT_EQUAL(t.matriz[0][0], 'A'); // 'a' é única na linha e coluna
    CU_ASSERT_EQUAL(t.matriz[1][0], 'B');
}

void teste_contar_maiusculas_linha_coluna() {
    Jogo j;
    j.linhas = 3;
    j.colunas = 3;

    // Caso 1: Sem repetições
    strcpy(j.matriz[0], "ABC");
    strcpy(j.matriz[1], "DEF");
    strcpy(j.matriz[2], "GHI");
    // A letra 'A' só aparece em (0,0)
    CU_ASSERT_EQUAL(contar_maiusculas_linha_coluna(&j, 0, 0), 0);

    // Caso 2: Uma repetição na linha
    strcpy(j.matriz[0], "ABA");
    strcpy(j.matriz[1], "DEF");
    strcpy(j.matriz[2], "GHI");
    // 'A' em (0,0) repete-se em (0,2)
    CU_ASSERT_EQUAL(contar_maiusculas_linha_coluna(&j, 0, 0), 1);

    // Caso 3: Uma repetição na coluna
    strcpy(j.matriz[0], "ABA");
    strcpy(j.matriz[1], "DBF");
    strcpy(j.matriz[2], "GHI");
    // 'B' em (0,1) aparece também em (1,1)
    CU_ASSERT_EQUAL(contar_maiusculas_linha_coluna(&j, 0, 1), 1);

    // Caso 4: Repetições na linha e coluna
    strcpy(j.matriz[0], "ABA");
    strcpy(j.matriz[1], "DBA");
    strcpy(j.matriz[2], "GHI");
    // 'A' em (0,2) aparece em (0,0) e (1,2)
    CU_ASSERT_EQUAL(contar_maiusculas_linha_coluna(&j, 0, 2), 2);

    // Caso 5: Letras minúsculas (ignorar)
    strcpy(j.matriz[0], "aBa");
    strcpy(j.matriz[1], "Dbc");
    strcpy(j.matriz[2], "gHi");
    // 'B' em (0,1) aparece uma vez, mas há minúsculas — deve contar só maiúsculas
    CU_ASSERT_EQUAL(contar_maiusculas_linha_coluna(&j, 0, 1), 0);

    // Caso 6: Repetição de letra mas minúscula (não conta)
    strcpy(j.matriz[0], "ABA");
    strcpy(j.matriz[1], "DbA");
    strcpy(j.matriz[2], "GhA"); // 'A' em (0,2), outras duas são minúsculas
    j.matriz[1][2] = 'a';  // minúscula
    j.matriz[2][2] = 'a';  // minúscula
    CU_ASSERT_EQUAL(contar_maiusculas_linha_coluna(&j, 0, 2), 1);
}

void teste_resolve_tabuleiro_exemplo() {
    Jogo j;

    j.linhas = 5;
    j.colunas = 5;

    strcpy(j.matriz[0], "ecadc");
    strcpy(j.matriz[1], "dcdec");
    strcpy(j.matriz[2], "bddce");
    strcpy(j.matriz[3], "cdeeb");
    strcpy(j.matriz[4], "accbb");

    bool resultado = resolveTabuleiro(&j);
    CU_ASSERT_TRUE(resultado);

    // Verificar a solução esperada
    CU_ASSERT_STRING_EQUAL(j.matriz[0], "E#ADC");
    CU_ASSERT_STRING_EQUAL(j.matriz[1], "DC#E#");
    CU_ASSERT_STRING_EQUAL(j.matriz[2], "B#DCE");
    CU_ASSERT_STRING_EQUAL(j.matriz[3], "CDE#B");
    CU_ASSERT_STRING_EQUAL(j.matriz[4], "A#CB#");
}

int main() {
    CU_initialize_registry();

    CU_pSuite suite = CU_add_suite("TestesTabuleiro", 0, 0);
    CU_add_test(suite, "Testes para carregar_tabuleiro", teste_carregar_tabuleiro);
    CU_add_test(suite, "Testes para pinta e risca", teste_pinta_risca);
    CU_add_test(suite, "Testes para guardarEstado", teste_guardar_estado);
    CU_add_test(suite, "Testes para verifica_restricoes", teste_verifica_restricoes);
    CU_add_test(suite, "Testes para desfazer um tabuleiro com histórico vazio", teste_desfazer_vazio);
    CU_add_test(suite, "Testes para desfazer um tabuleiro com 1 estado", teste_desfazer_estado);
    CU_add_test(suite, "Testes para desfazer um tabuleiro com vários estados", teste_desfazer_estados); 
    CU_add_test(suite, "Testes para caminho_branco e procuraCaminho", teste_caminho_branco);
    CU_add_test(suite, "Testes para ajudar", teste_ajudar);
    CU_add_test(suite, "Testes para aplicarRegras", teste_aplicar_regras);
    CU_add_test(suite, "Testes para verificaMinusculas", teste_verifica_minusculas);
    CU_add_test(suite, "Testes para casasEspeciais", teste_casas_especiais);
    CU_add_test(suite, "Testes para contar_maiusculas_linha_coluna", teste_contar_maiusculas_linha_coluna);
    CU_add_test(suite, "Teste do tabuleiro de exemplo com resolveTabuleiro", teste_resolve_tabuleiro_exemplo);

    CU_basic_set_mode(CU_BRM_VERBOSE);
    CU_basic_run_tests();
    CU_cleanup_registry();
    return 0;
}
