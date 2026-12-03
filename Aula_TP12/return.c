/**
 * @file return.c
 * @author Pedro Fonseca (pf@ua.pt)
 * @brief Criação de um array dentro de uma função e passagem à função
 *        "chamadora" de um ponteiro para esse array. Demonstra o controle
 *        do tempo de vida do array pelo programador.
 * @version 0.2
 * @date 2025-11-16
 *
 * @copyright Copyright (c) 2025
 *
 */
#include <stdio.h>
#include <stdlib.h>

double *criaArray(unsigned int n);

int main(void) {
  double *pval;
  unsigned int nElem;

  printf("Número de elementos? ");
  /* scanf() devolve o número de valores lidos com sucesso */
  if (scanf("%u", &nElem) != 1 || nElem == 0) {
    fprintf(stderr, "Número de elementos inválido!\n");
    return 1;
  }

  pval = criaArray(nElem);

  /* O array foi criado dentro de criaArray(), mas continua a existir:
   * só deixa de existir quando for chamado free() */
  if (pval == NULL) {
    fprintf(stderr, "Falha a alocar memória para o vetor!\n");
    return 1;
  }

  pval[nElem - 1] = 1.0 / 3;

  printf("O valor é: %f\n", pval[nElem - 1]);

  /* Quem recebe o ponteiro fica responsável por libertar a memória */
  free(pval);
  return 0;
}

/**
 * @brief Cria um array de n doubles em memória dinâmica.
 * @param n número de elementos
 * @return ponteiro para o array, ou NULL se a alocação falhar
 */
double *criaArray(unsigned int n) {

  double *plocal;

  plocal = malloc(n * sizeof *plocal);

  /* plocal (a variável) deixa de existir quando a função termina,
   * mas a memória para onde aponta continua reservada */
  return plocal;
}

/**
 * @brief Cria array da forma errada
 *
 * Neste caso, o array alocal é uma variável local (automática), criada
 * na stack. Deixa de existir quando a função termina, e o espaço que
 * ocupava pode ser reutilizado.
 * O ponteiro devolvido ao main() aponta, por isso, para memória que já
 * não pertence ao array (dangling pointer). Usá-lo é comportamento
 * indefinido: o programa pode terminar com erro, ler valores errados
 * ou até parecer funcionar corretamente.
 *
 * @param n número de elementos do array
 * @return double* ponteiro inválido -- NÃO deve ser usado
 */
double *criaArrayErrado(unsigned int n) {
  double alocal[n];
  return alocal;   /* ERRO: alocal deixa de existir quando a função termina */
}