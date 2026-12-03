/**
 * @file cresce.c
 * @author Pedro Fonseca (pf@ua.pt)
 * @brief Exemplo de gestão do tamanho do array durante a execução do programa.
 * @version 0.2
 * @date 2025-11-16
 *
 * @copyright Copyright (c) 2025
 *
 */
#include <stdio.h>
#include <stdlib.h>

int main(void) {

  /* arraySize guarda o tamanho do array */
  /* O valor inicial é 5 */
  unsigned int arraySize = 5;

  /* Cria array inicialmente com 5 posições */
  double *pVal = calloc(arraySize, sizeof *pVal);
  if (pVal == NULL) {
    fprintf(stderr, "Falha a alocar memória para o vetor!\n");
    return 1;
  }

  unsigned int currentItem = 0;

  double tmp;

  /* Lê valores até ser introduzido 0, ou até a leitura falhar
   * (valor não numérico ou fim do input) */
  printf("Valor (0 para terminar)? ");
  while (scanf("%lf", &tmp) == 1 && tmp != 0.0) {
    pVal[currentItem] = tmp;
    currentItem++;
    if (currentItem == arraySize) {
      /* Aumenta o tamanho do array em 5 posições */
      arraySize += 5;
      printf("Tamanho agora é %u\n", arraySize);
      /* O resultado de realloc() é guardado num ponteiro temporário:
       * se falhar, devolve NULL, mas o bloco original continua válido */
      double *pNovo = realloc(pVal, arraySize * sizeof *pVal);
      if (pNovo == NULL) {
        fprintf(stderr, "Falha a aumentar o vetor!\n");
        free(pVal);
        return 1;
      }
      /* O bloco pode ter mudado de sítio: pVal passa a apontar
       * para o novo endereço. As novas posições NÃO vêm a zero */
      pVal = pNovo;
    }
    printf("Valor (0 para terminar)? ");
  }

  for (unsigned int i = 0; i < currentItem; i++) {
    printf("%3u: %8.2f\n", i, pVal[i]);
  }

  free(pVal);
  return 0;
}