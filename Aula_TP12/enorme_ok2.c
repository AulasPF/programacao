/**
 * @file enorme_calloc.c
 * @author Pedro Fonseca (pf@ua.pt)
 * @brief Exemplo de criação de um array com memória dinâmica com calloc()
 * @version 0.2
 * @date 2025-11-16
 *
 * @copyright Copyright (c) 2025
 *
 * Comparar com enorme.c e enorme_ok.c: aumentar o tamanho do array,
 * multiplicando por 100; voltar a compilar e correr.
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#ifndef M_PI    /* M_PI não faz parte do C standard */
#define M_PI 3.14159265358979323846
#endif

int main(void){
    /* n vai guardar o tamanho do array */
    const size_t n = 10000000;

    /* Cria vetor, um ponteiro para double */
    double *vetor;
    
	/* Pede memória para guardar n valores do tipo double e
     * coloca vetor a apontar para essa memória.
     * Ao contrário de malloc(), calloc() coloca toda a memória a zero
     * e verifica se n * sizeof *vetor excede o tamanho máximo possível */
    vetor = calloc(n, sizeof *vetor);
    
	/* Testa se a memória foi corretamente alocada */
    if(vetor == NULL){
        /* Se falhou, imprime mensagem de erro */
        fprintf(stderr, "Falha a alocar memória para o vetor!\n");
        return 1;
    }
    
	/* A memória foi inicializada a zero pelo calloc() */
    printf("O valor da posição 0 é %f\n", vetor[0]);
    
	/* Para teste, atribui um valor à última posição do array... */
    vetor[n-1] = M_PI;
    /* ... e imprime essa posição */
    printf("O valor da posição %zu é %f\n", n-1, vetor[n-1]);
    
	/* Liberta a memória */
    free(vetor);
    
	return 0;
}