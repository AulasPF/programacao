/**
 * @file realloc.c
 * @author Pedro Fonseca (pf@ua.pt)
 * @brief Exemplo de realocação de memória.
 * @version 0.1
 * @date 2025-11-16
 * 
 * @copyright Copyright (c) 2025
 * 
 * Sugestão: 
 * Correr o programa com 
 * $ (ulimit -v 10000; ./realloc)
 * para limitar a memória disponível. 
 * 
 */
#include <stdio.h>
#include <stdlib.h>

int main() {

  double *ptr, *tmp;

  ptr = malloc(10 * sizeof(double));

  ptr[9] = 3.14159;

  tmp = realloc(ptr, 200000 * sizeof(double));

  if (tmp == NULL) {
    fprintf(stderr, "Erro a alocar memória!\n");
    return 1;
  } else {
    ptr = tmp;
  }

  ptr[19] = 2.71828;

  printf("[9]: %.4lf\t[19]: %.4lf\n", ptr[9], ptr[19]);

  return 0;
}