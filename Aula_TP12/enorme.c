/**
 * @file enorme.c
 * @author Pedro Fonseca (pf@ua.pt)
 * @brief Exemplo dos problemas que podem ocorrer com VLAs de grande tamanho.
 * @version 0.3
 * @date 2025-11-16
 *
 * @copyright Copyright (c) 2025
 *
 * Compilar e correr. Ir progressivamente aumentando o tamanho do array,
 * multiplicando por 100; voltar a compilar e correr.
 */
#include <math.h>
#include <stddef.h>
#include <stdio.h>

#ifndef M_PI /* M_PI não faz parte do C standard */
#define M_PI 3.14159265358979323846
#endif

int main(void) {
	
    /* n vai guardar o tamanho do array; como não é uma constante
       de compilação, vetor é um VLA, criado na stack */
    const size_t n = 100000;

    /* Cria o vetor */
    double vetor[n];
    
	/* Mostra onde fica o vetor e quanto espaço ocupa na stack */
    printf("Endereço do vetor: %p\n", (void *)vetor);
    printf("Tamanho do vetor: %zu bytes\n", sizeof vetor);
    
	/* Para teste, atribui um valor à última posição do array... */
    vetor[n - 1] = M_PI;
    
	/* ... e imprime essa posição */
    printf("O valor da posição %zu é %f\n", n - 1, vetor[n - 1]);
    
	return 0;
}