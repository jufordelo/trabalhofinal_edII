#include <stdio.h>

#define CAMPOS       5   
#define MAX_FILTROS  100  
#define MAX_TUPLAS   32 
#define TAM_HASH     16   

typedef struct {
    int mascara;
    int cabeca[TAM_HASH];
} Tupla;

static Tupla tuplas[MAX_TUPLAS];       
static int num_tuplas = 0;

static int proximo[MAX_FILTROS];       
static int (*base)[CAMPOS] = NULL;    
static int construido = 0;             

int buscar_filtro(int pacote[5], int filtros[][5], int quantidade);

static int calcular_mascara(int filtro[CAMPOS]) {
    int mascara = 0;
    for (int i = 0; i < CAMPOS; i++) {
        if (filtro[i] != -1) {
            mascara |= (1 << i);
        }
    }
    return mascara;
}
static int calcular_hash(int valores[CAMPOS], int mascara) {
    unsigned int h = 17;
    for (int i = 0; i < CAMPOS; i++) {
        if (mascara & (1 << i)) {
            h = h * 31 + (unsigned int)valores[i];
        }
    }
    return (int)(h % TAM_HASH);
}

static int achar_ou_criar_tupla(int mascara) {
    for (int t = 0; t < num_tuplas; t++) {
        if (tuplas[t].mascara == mascara) {
            return t;
        }
    }
    int t = num_tuplas++;
    tuplas[t].mascara = mascara;
    for (int b = 0; b < TAM_HASH; b++) {
        tuplas[t].cabeca[b] = -1;
    }
    return t;
}

static void construir_tss(int filtros[][5], int quantidade) {
    base = filtros;
    num_tuplas = 0;

    for (int i = 0; i < quantidade; i++) {
        int mascara = calcular_mascara(filtros[i]);
        int t = achar_ou_criar_tupla(mascara);
        int b = calcular_hash(filtros[i], mascara);

        /* insere no início da lista do bucket */
        proximo[i] = tuplas[t].cabeca[b];
        tuplas[t].cabeca[b] = i;
    }
    construido = 1;
}

static int casa(int pacote[CAMPOS], int filtro[CAMPOS], int mascara) {
    for (int i = 0; i < CAMPOS; i++) {
        if ((mascara & (1 << i)) && pacote[i] != filtro[i]) {
            return 0;
        }
    }
    return 1;
}

int buscar_filtro(int pacote[5], int filtros[][5], int quantidade) {
    if (!construido) {
        construir_tss(filtros, quantidade);
    }

    int melhor = -1;

    for (int t = 0; t < num_tuplas; t++) {
        int mascara = tuplas[t].mascara;
        int b = calcular_hash(pacote, mascara);

        for (int j = tuplas[t].cabeca[b]; j != -1; j = proximo[j]) {
            if (casa(pacote, base[j], mascara)) {
                if (melhor == -1 || j < melhor) {
                    melhor = j;
                }
            }
        }
    }
    return melhor;
}
