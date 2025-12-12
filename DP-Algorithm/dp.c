#include <stdio.h>
#include <stdlib.h>

/*
    Murilo Ortega Pereira - 16893917
    Joao Marcelo Faria - 5587582
    Guilherme Rodrigues de Oliveira - 16907161
*/

int main() {
    int total_linhas, total_colunas;

    /* leitura da grade */
    if (scanf("%d %d", &total_linhas, &total_colunas) != 2) {
        return 1;
    }

    int total_nos = total_linhas * total_colunas;

    
    int *peso_direita = malloc(total_nos * sizeof(int));
    int *peso_baixo   = malloc(total_nos * sizeof(int));

    if (!peso_direita || !peso_baixo) {
        free(peso_direita);
        free(peso_baixo);
        return 1;
    }

    for (int i = 0; i < total_nos; i++) {
        peso_direita[i] = 0;
        peso_baixo[i]   = 0;
    }

    
    int origem, destino, peso;
    while (scanf("%d %d %d", &origem, &destino, &peso) == 3) {

        
        if (destino == origem + 1) {
            peso_direita[origem] = peso;
        }
        
        else if (destino == origem + total_colunas) {
            peso_baixo[origem] = peso;
        }
    }

    
    int *melhor_caminho = malloc(total_nos * sizeof(int));
    if (!melhor_caminho) {
        free(peso_direita);
        free(peso_baixo);
        return 1;
    }

    for (int i = 0; i < total_nos; i++) {
        melhor_caminho[i] = 0;
    }

    
    for (int indice = 0; indice < total_nos; indice++) {

        int linha_atual  = indice / total_colunas;
        int coluna_atual = indice % total_colunas;

        
        if (coluna_atual > 0) {
            int indice_esquerda = indice - 1;

            
            if (peso_direita[indice_esquerda] >= 0) {
                int valor = melhor_caminho[indice_esquerda] + peso_direita[indice_esquerda];
                if (valor > melhor_caminho[indice]) {
                    melhor_caminho[indice] = valor;
                }
            }
        }

        
        if (linha_atual > 0) {
            int indice_cima = indice - total_colunas;

            if (peso_baixo[indice_cima] >= 0) {
                int valor = melhor_caminho[indice_cima] + peso_baixo[indice_cima];
                if (valor > melhor_caminho[indice]) {
                    melhor_caminho[indice] = valor;
                }
            }
        }
    }

    
    printf("%d\n", melhor_caminho[total_nos - 1]);

    free(melhor_caminho);
    free(peso_direita);
    free(peso_baixo);

    return 0;
}
