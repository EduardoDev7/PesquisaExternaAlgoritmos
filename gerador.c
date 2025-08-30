#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h> 

#define TAM 5000
#define NUM_REGISTROS 100
#define NUM 10000

typedef struct {
    int chave;
    long int dado1;
    char dado2[TAM];
} Registro;

int main(int argc, char *argv[]) {
    int i, tamPalavra, j;
    FILE *arquivo;
    Registro item;

    if (argc < 2) {
        printf("Uso: %s <ordem>\n", argv[0]);
        return -1;
    }

    char ordem = argv[1][0]; // 'R', 'C', ou 'D'

    arquivo = fopen("teste.bin", "wb");

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo para escrita");
        exit(1);
    }

    srand(time(NULL));

    for (i = 0; i < NUM_REGISTROS; i++) {
        // Gera a chave de acordo com a forma que o arquivo deverá ser ordenado
        if (ordem == 'R') {
            item.chave = 1 + rand() % NUM_REGISTROS;
        } else if (ordem == 'C') {
            item.chave = i + 1;
        } else if (ordem == 'D') {
            item.chave = NUM_REGISTROS - i;
        } else {
            printf("\nComando Inválido de Ordenação\n");
            fclose(arquivo);
            return -1;
        }

        // Gera um dado aleatorio
        item.dado1 = rand() % NUM;

        // Gera uma string aleatoria
        tamPalavra = 1 + rand() % TAM;

        for (j = 0; j < tamPalavra; j++) {
            item.dado2[j] = 65 + rand() % 26;
        }

        item.dado2[j] = '\0'; 

        fwrite(&item, sizeof(Registro), 1, arquivo);
    }

    fclose(arquivo);
    return 0;
}

