/*
 * armadilhas.c — Armadilhas da linguagem C
 * 41988-Programação, DETI / Universidade de Aveiro, 2026-27
 * Aula TP14 (inspirada em A. Koenig, "C Traps and Pitfalls")
 *
 * Todas as armadilhas deste ficheiro COMPILAM. Algumas produzem resultados
 * errados, outras têm comportamento indefinido. Para cada uma:
 *   1. Leia o código e preveja o resultado ANTES de executar.
 *   2. Execute e compare com a previsão.
 *   3. Explique a diferença e corrija o código.
 *
 * Compilação (experimente as três e compare os avisos e o comportamento):
 *   gcc -std=c17 armadilhas.c -o armadilhas
 *   gcc -std=c17 -Wall -Wextra armadilhas.c -o armadilhas
 *   gcc -std=c17 -Wall -Wextra -g -fsanitize=address,undefined armadilhas.c -o armadilhas
 *
 * Execução:
 *   ./armadilhas        -> lista as armadilhas
 *   ./armadilhas 3      -> executa a armadilha n.º 3
 *   printf 'Aveiro\377fim' | ./armadilhas 10   -> armadilha 10 (lê do teclado)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---------- 1. Comparação ou atribuição? ---------- */
void armadilha01(void)
{
    int nota = 8;

    if (nota = 10)
        printf("Parabéns, nota máxima!\n");
    else
        printf("Nota: %d\n", nota);

    printf("Valor final de nota: %d\n", nota);
}

/* ---------- 2. Precedência de operadores ---------- */
void armadilha02(void)
{
    int n = 6;

    /* Pretende-se testar se o bit menos significativo de n é zero (n par) */
    if (n & 1 == 0)
        printf("%d é par\n", n);
    else
        printf("%d é ímpar\n", n);
}

/* ---------- 3. Um ponto e vírgula a mais ---------- */
void armadilha03(void)
{
    int i, soma = 0;

    /* Soma dos inteiros de 1 a 5 */
    for (i = 1; i <= 5; i++);
        soma += i;

    printf("Soma de 1 a 5 = %d\n", soma);
}

/* ---------- 4. A que if pertence o else? ---------- */
void armadilha04(void)
{
    int temperatura = 5;

    if (temperatura > 0)
        if (temperatura > 30)
            printf("Está calor\n");
    else
        printf("Temperatura negativa\n");

    printf("(temperatura = %d)\n", temperatura);
}

/* ---------- 5. switch sem break ---------- */
void armadilha05(void)
{
    int dia = 6; /* 1 = segunda-feira, ..., 7 = domingo */

    switch (dia) {
    case 6:
        printf("Sábado\n");
    case 7:
        printf("Domingo\n");
    default:
        printf("Dia útil\n");
    }
}

/* ---------- 6. Divisão inteira ---------- */
void armadilha06(void)
{
    int aprovados = 2, inscritos = 3;
    double percentagem = aprovados / inscritos * 100;

    printf("Taxa de aprovação: %.1f %%\n", percentagem);
}

/* ---------- 7. Inteiros sem sinal ---------- */
void armadilha07(void)
{
    char palavra[] = "ab";

    /* Pretende-se saber se a palavra tem mais de 3 letras */
    if (strlen(palavra) - 3 > 0)
        printf("\"%s\" tem mais de 3 letras\n", palavra);
    else
        printf("\"%s\" tem 3 letras ou menos\n", palavra);
}

/* ---------- 8. Comparar números reais ---------- */
void armadilha08(void)
{
    double soma = 0.0;
    int i;

    for (i = 0; i < 10; i++)
        soma += 0.1;

    if (soma == 1.0)
        printf("10 x 0.1 é igual a 1.0\n");
    else
        printf("10 x 0.1 é diferente de 1.0 (soma = %.17f)\n", soma);
}

/* ---------- 9. Macros não são funções ---------- */
#define QUADRADO(x) x * x

void armadilha09(void)
{
    int a = 2;

    printf("QUADRADO(%d + 1) = %d\n", a, QUADRADO(a + 1));
}

/* ---------- 10. getchar() devolve int, não char ---------- */
void armadilha10(void)
{
    char c;
    int contador = 0;

    /* Conta os caracteres lidos até ao fim da entrada */
    while ((c = getchar()) != EOF)
        contador++;

    printf("Foram lidos %d caracteres\n", contador);
}

/* ---------- 11. Índices de um array ---------- */
void armadilha11(void)
{
    int notas[5];
    int i;

    for (i = 0; i <= 5; i++)
        notas[i] = 20;

    printf("Notas: %d %d %d %d %d\n",
           notas[0], notas[1], notas[2], notas[3], notas[4]);
}

/* ---------- 12. Espaço para o '\0' ---------- */
void armadilha12(void)
{
    char cidade[5];

    strcpy(cidade, "Aveiro");
    printf("Cidade: %s\n", cidade);
}

/* ---------- Programa principal ---------- */
int main(int argc, char *argv[])
{
    int n;

    if (argc < 2) {
        printf("Utilização: %s <número da armadilha (1 a 12)>\n\n", argv[0]);
        printf(" 1. Comparação ou atribuição?\n");
        printf(" 2. Precedência de operadores\n");
        printf(" 3. Um ponto e vírgula a mais\n");
        printf(" 4. A que if pertence o else?\n");
        printf(" 5. switch sem break\n");
        printf(" 6. Divisão inteira\n");
        printf(" 7. Inteiros sem sinal\n");
        printf(" 8. Comparar números reais\n");
        printf(" 9. Macros não são funções\n");
        printf("10. getchar() devolve int, não char\n");
        printf("11. Índices de um array\n");
        printf("12. Espaço para o '\\0'\n");
        return 0;
    }

    n = atoi(argv[1]);
    switch (n) {
    case 1:  armadilha01(); break;
    case 2:  armadilha02(); break;
    case 3:  armadilha03(); break;
    case 4:  armadilha04(); break;
    case 5:  armadilha05(); break;
    case 6:  armadilha06(); break;
    case 7:  armadilha07(); break;
    case 8:  armadilha08(); break;
    case 9:  armadilha09(); break;
    case 10: armadilha10(); break;
    case 11: armadilha11(); break;
    case 12: armadilha12(); break;
    default:
        printf("Armadilha inexistente (1 a 12)\n");
        return 1;
    }
    return 0;
}
