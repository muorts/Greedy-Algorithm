#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define TAM_LINHA 256
/*
    Murilo Ortega Pereira - 16893917
    Joao Marcelo Faria - 5587582
    Guilherme Rodrigues de Oliveira - 16907161
*/

char* concatenar_string(char *string1, char *string2, int overlap){
    if(!string1 || !string2 ) return 0;
    int len1 = strlen(string1);
    int len2 = strlen(string2);
    int oqsai = len2 - overlap < 0 ? 0 : len2 - overlap;

    char *resultado = malloc(len1 + oqsai +1);
    if(!resultado) return NULL;
    memcpy(resultado, string1, len1);
    if (oqsai > 0) memcpy(resultado + len1, string2 + overlap, oqsai);
    resultado[len1 + oqsai] = '\0';
    return resultado;
}

int verifica_substring(char *string1, char *string2){
    int len1 = strlen(string1);
    int len2 = strlen(string2);

    //Verifica se a string 2 está  na string 1
    if(strstr(string1,string2)!=NULL) return len2;
    //Verifica se a string 1 está  na string 2
    if(strstr(string2,string1)!=NULL) return len1;
    
    int minlen = len1 < len2 ? len1 : len2;
    //Se não for nenhuma dessa possibilidades, tenta verificar se a string 1 está de alguma forma na string 2, qual é o overlap máximo.
    for (int k = minlen; k >= 1; k--) {
        if (strncmp(string1+(len1-k),string2,k ) == 0) return k;
    }
    return 0; 
}

void limpa_buffer(){
    char c;
    while((c = getchar()) != '\n' && c != EOF);
}
int main() {
    int n, overlap_max[3], overlap = 0;
    scanf("%d ", &n);
    
    char **strings = malloc(n * sizeof(char*));
    if(!strings) return 1;
    
    for(int i = 0; i < n; i++)
    {
        strings[i] = malloc(TAM_LINHA* sizeof(char));
        
        fgets(strings[i], TAM_LINHA, stdin);
        strings[i] = realloc(strings[i],(TAM_LINHA - strcspn(strings[i],"\r\n")+1));
        strings[i][strcspn(strings[i],"\r\n")] = '\0';
    }
    while (n> 1)
    {
        overlap_max[0] = 0;
        overlap_max[1] = 1;
        overlap_max[2] = -1;    

        for(int i = 0; i < n; i++)
        {
            for(int j = 0; j < n; j++){
                if(i == j) continue;

                overlap = verifica_substring(strings[i],strings[j]);

                if(overlap > overlap_max[2]){
                    overlap_max[0] = i;
                    overlap_max[1] = j; 
                    overlap_max[2] = overlap;
                }
            }
            
        }

        
        char *primeira_posicao = NULL;


        if (strstr(strings[overlap_max[0]], strings[overlap_max[1]]) != NULL) {
            primeira_posicao = strdup(strings[overlap_max[0]]);
        }
        // se reads[i] está dentro de reads[j], resultado é reads[j]
        else if (strstr(strings[overlap_max[1]], strings[overlap_max[0]]) != NULL) {
            primeira_posicao = strdup(strings[overlap_max[1]]);
        }
        else {
            primeira_posicao = concatenar_string(strings[overlap_max[0]], strings[overlap_max[1]], overlap_max[2]);
        }
        if (!primeira_posicao) {
            // falha alocação: libera e sai
            for (int k = 0; k < n; ++k) free(strings[k]);
            free(strings);
            return 1;
        }


        // monta novo array com merged em pos 0 e os demais (na ordem original) exceto best_i e best_j
        char **novas_strings = malloc((n+1) * sizeof(char*));
        if (!novas_strings) { free(primeira_posicao); for (int k = 0; k < n; ++k) free(strings[k]); free(strings); return 1; }

        int index = 0;
        novas_strings[index++] = primeira_posicao;
        
        for (int k = 0; k < n; ++k) {
            if (k == overlap_max[1] || k == overlap_max[0]) {
                // iremos liberar as duas reads originais
                free(strings[k]);
                continue;
            }
            novas_strings[index++] = strings[k];
        }
        free(strings);
        strings = novas_strings;

        n--;
        
    }
    printf("%s\n", strings[0]);
    free(strings[0]);
    free(strings);

    strings = NULL;
    return 0;
    
}