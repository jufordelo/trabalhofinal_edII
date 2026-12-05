#include <stdio.h>

/*
 A função buscar_filtro será implementada no código principal.
 Ela deve retornar a posição do filtro que corresponde ao pacote.
 Se nenhum filtro corresponder, deve retornar -1.

 Nesta versão simples, -1 no filtro significa "qualquer valor".
*/

int buscar_filtro(int pacote[5], int filtros[][5], int quantidade);

int main() {
    int aprovados = 0;
    int total = 4;

    int filtros[3][5] = {
        {1, 2, 6, -1, 80},
        {1, 2, 17, -1, 53},
        {-1, -1, 6, -1, -1}
    };

    int pacote1[5] = {1, 2, 6, 5000, 80};
    int pacote2[5] = {1, 2, 17, 4000, 53};
    int pacote3[5] = {1, 2, 6, 5000, 443};
    int pacote4[5] = {9, 9, 1, 1000, 22};

    printf("Testes simples do TSS\n\n");

    if (buscar_filtro(pacote1, filtros, 3) == 0) {
        printf("[OK] Pacote TCP na porta 80\n");
        aprovados++;
    } else {
        printf("[ERRO] Pacote TCP na porta 80\n");
    }

    if (buscar_filtro(pacote2, filtros, 3) == 1) {
        printf("[OK] Pacote UDP na porta 53\n");
        aprovados++;
    } else {
        printf("[ERRO] Pacote UDP na porta 53\n");
    }

    if (buscar_filtro(pacote3, filtros, 3) == 2) {
        printf("[OK] Pacote TCP em outra porta\n");
        aprovados++;
    } else {
        printf("[ERRO] Pacote TCP em outra porta\n");
    }

    if (buscar_filtro(pacote4, filtros, 3) == -1) {
        printf("[OK] Pacote sem filtro correspondente\n");
        aprovados++;
    } else {
        printf("[ERRO] Pacote sem filtro correspondente\n");
    }

    printf("\nResultado: %d de %d testes passaram.\n", aprovados, total);

    return 0;
}