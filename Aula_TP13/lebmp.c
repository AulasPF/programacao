/**
 * @file lebmp.c
 * @brief Lê um ficheiro BMP (24 bits, sem compressão), guarda os píxeis
 *        num array criado com memória dinâmica, processa-os e grava o
 *        resultado num novo ficheiro BMP.
 *
 * Utilização:
 * $ gcc -Wall -Wextra -std=c17 lebmp.c -o lebmp
 * $ ./lebmp entrada.bmp saida.bmp
 *
 * Nota: só aceita BMP com cabeçalho de 54 bytes. Para converter uma
 * imagem qualquer para este formato:
 * $ convert foto.jpg BMP3:foto.bmp
 */
#include <stdio.h>
#include <stdlib.h>

#define TAM_CABECALHO 54 /* 14 bytes (cabeçalho BMP) + 40 bytes (DIB) */

/* Junta 4 bytes (little-endian) num inteiro */
int le4bytes(const unsigned char *p)
{
  return p[0] | (p[1] << 8) | (p[2] << 16) | ((unsigned) p[3] << 24);
}

/* Altera os píxeis da imagem.
 * Cada píxel ocupa 3 bytes, pela ordem Azul, Verde, Vermelho (B, G, R).
 * No fim de cada linha pode haver bytes de enchimento (padding),
 * por isso o início de cada linha calcula-se com bytesPorLinha. */
void processaPixeis(unsigned char *pixeis, int largura, int altura,
                    int bytesPorLinha)
{
  for (int lin = 0; lin < altura; lin++) {
    for (int col = 0; col < largura; col++) {
      /* Posição do píxel (lin, col) no array */
      int i = lin * bytesPorLinha + col * 3;

      /* Ler as três cores do píxel */
      unsigned char azul     = pixeis[i];
      unsigned char verde    = pixeis[i + 1];
      unsigned char vermelho = pixeis[i + 2];

      /* >>> Alterar aqui os valores de azul, verde e vermelho <<< */
      /* (para já, ficam inalterados) */

      int media = (azul+verde+vermelho)/3;
      azul = vermelho = verde = media; 

      /* Guardar as novas cores no píxel */
      pixeis[i]     = azul;
      pixeis[i + 1] = verde;
      pixeis[i + 2] = vermelho;
    }
  }
}

int main(int argc, char *argv[])
{
  /* 1. Verificar os argumentos */
  if (argc != 3) {
    fprintf(stderr, "Uso: %s entrada.bmp saida.bmp\n", argv[0]);
    return 1;
  }

  /* 2. Abrir o ficheiro em modo binário */
  FILE *fp = fopen(argv[1], "rb");
  if (fp == NULL) {
    perror("Erro a abrir o ficheiro");
    return 1;
  }

  /* 3. Ler o cabeçalho (54 bytes) */
  unsigned char cabecalho[TAM_CABECALHO];
  if (fread(cabecalho, 1, TAM_CABECALHO, fp) != TAM_CABECALHO) {
    fprintf(stderr, "Ficheiro demasiado pequeno.\n");
    fclose(fp);
    return 1;
  }

  /* Um BMP começa sempre pelas letras 'B' e 'M' */
  printf("Cabeçalho: %c%c\n",cabecalho[0],cabecalho[1]);
  if (cabecalho[0] != 'B' || cabecalho[1] != 'M') {
    fprintf(stderr, "O ficheiro não é um BMP.\n");
    fclose(fp);
    return 1;
  }

  /* 4. Obter a informação do cabeçalho */
  int offset  = le4bytes(&cabecalho[10]); /* onde começam os píxeis */
  int largura = le4bytes(&cabecalho[18]);
  int altura  = le4bytes(&cabecalho[22]);
  int bits    = cabecalho[28];            /* bits por píxel */

  if (bits != 24) {
    fprintf(stderr, "Só são suportadas imagens de 24 bits.\n");
    fclose(fp);
    return 1;
  }
  if (offset != TAM_CABECALHO) {
    fprintf(stderr, "Só são suportadas imagens com cabeçalho de 54 bytes.\n");
    fclose(fp);
    return 1;
  }
  if (altura < 0) {
    altura = -altura; /* altura negativa: linhas guardadas de cima para baixo */
  }

  /* Cada linha ocupa 3 bytes por píxel, arredondado a múltiplo de 4 */
  int bytesPorLinha = (largura * 3 + 3) / 4 * 4;
  int tamanho = bytesPorLinha * altura;

  /* 5. Reservar memória para os píxeis */
  unsigned char *pixeis = malloc(tamanho);
  if (pixeis == NULL) {
    fprintf(stderr, "Erro a reservar memória.\n");
    fclose(fp);
    return 1;
  }

  /* 6. Saltar para o início dos píxeis e lê-los para o array */
  fseek(fp, offset, SEEK_SET);
  if (fread(pixeis, 1, tamanho, fp) != (size_t) tamanho) {
    fprintf(stderr, "Erro a ler os píxeis.\n");
    free(pixeis);
    fclose(fp);
    return 1;
  }
  fclose(fp);

  /* 7. Mostrar o que foi lido */
  printf("Imagem: %d x %d píxeis, %d bytes lidos\n", largura, altura, tamanho);
  printf("Primeiro píxel (B,G,R): %d, %d, %d\n", pixeis[0], pixeis[1], pixeis[2]);

  /* 8. Processar os píxeis */
  processaPixeis(pixeis, largura, altura, bytesPorLinha);

  /* 9. Gravar o novo ficheiro: o mesmo cabeçalho, seguido dos píxeis */
  FILE *fsaida = fopen(argv[2], "wb");
  if (fsaida == NULL) {
    perror("Erro a criar o ficheiro de saída");
    free(pixeis);
    return 1;
  }
  fwrite(cabecalho, 1, TAM_CABECALHO, fsaida);
  fwrite(pixeis, 1, tamanho, fsaida);
  fclose(fsaida);
  printf("Imagem gravada em %s\n", argv[2]);

  /* 10. Libertar a memória */
  free(pixeis);
  return 0;
}
