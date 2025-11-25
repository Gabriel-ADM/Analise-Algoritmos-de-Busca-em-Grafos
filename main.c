#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "libgrafo.h"

void montarArquivo(char *buffer, const char *pasta, const char *nomeArquivo) {
    sprintf(buffer, "%s/%s", pasta, nomeArquivo);
}

void grafoMagico(char *nomeEntrada, int verticeInicial, char *algoritmo) {
    printf("Analise de Grafo para: %s\n", nomeEntrada);
    printf("================================================\n");

    char nomeBase[256];
    strcpy(nomeBase, nomeEntrada);
    
    // Remove extensao (ex: .txt) procurando o último ponto
    char *ponto = strrchr(nomeBase, '.');
    if (ponto != NULL) {
        *ponto = '\0';
    }
    char pastaSaida[512];
    sprintf(pastaSaida, "results/%s", nomeBase);

    // "mkdir -p" cria a pasta (Linux/Mac/WSL)
    char comandoMkdir[1024];
    #ifdef _WIN32
        sprintf(comandoMkdir, "mkdir results\\%s", nomeBase);
    #else
        sprintf(comandoMkdir, "mkdir -p %s", pastaSaida);
    #endif
    system(comandoMkdir);
    printf("Diretorio de saida: %s\n", pastaSaida);

    char pListaInfo[512], pListaDFS[512], pListaBFS[512], pListaComp[512];
    char pMatrizInfo[512], pMatrizDFS[512], pMatrizBFS[512], pMatrizComp[512];

    montarArquivo(pListaInfo, pastaSaida, "saida_lista.txt");
    montarArquivo(pListaDFS, pastaSaida, "dfs_lista_saida.csv");
    montarArquivo(pListaBFS, pastaSaida, "bfs_lista_saida.csv");
    montarArquivo(pListaComp, pastaSaida, "comp_conexos_lista.csv");
    
    montarArquivo(pMatrizInfo, pastaSaida, "saida_matriz.txt");
    montarArquivo(pMatrizDFS, pastaSaida, "dfs_matriz_saida.csv");
    montarArquivo(pMatrizBFS, pastaSaida, "bfs_matriz_saida.csv");
    montarArquivo(pMatrizComp, pastaSaida, "comp_conexos_matriz.csv");

    FILE *grafoFile = lerArquivo(nomeEntrada);
    int n = getQtVertices(grafoFile);
    printf("Grafo possui %d vertices.\n", n);

    printf("\n--- [LISTA] ---");
    
    clock_t inicio = clock();
    GrafoLista* lista = loadGrafoLista(grafoFile);
    if (!strcmp(algoritmo, "BFS")) grafoListaBFS(lista, verticeInicial, pListaBFS);
    if (!strcmp(algoritmo, "DFS")) grafoListaDFS(lista, verticeInicial, pListaDFS);
    clock_t fim = clock();
    
    grafoListaInfo(lista, pListaInfo);
    componentesConexosLista(lista, pListaComp);
    liberaGrafoLista(lista);
    
    printf("Tempo Total (Lista): %.6f segundos\n", (double)(fim - inicio) / CLOCKS_PER_SEC);

    printf("\n--- [MATRIZ] ---\n");
    
    rewind(grafoFile); // importante
    
    inicio = clock();
    GrafoMatriz* matriz = loadGrafoMatriz(grafoFile);
    if (!strcmp(algoritmo, "BFS")) grafoMatrizBFS(matriz, verticeInicial, pMatrizBFS);
    if (!strcmp(algoritmo, "DFS")) grafoMatrizDFS(matriz, verticeInicial, pMatrizDFS);
    fim = clock();
    
    grafoMatrizInfo(matriz, pMatrizInfo);
    componentesConexosMatriz(matriz, pMatrizComp);
    liberaGrafoMatriz(matriz);
    
    printf("Tempo Total (Matriz): %.6f segundos\n", (double)(fim - inicio) / CLOCKS_PER_SEC);
    
    fclose(grafoFile);
    printf("\nResultados em: %s/\n", pastaSaida);
}

int main(int argc, char const *argv[])
{
    char *arquivo = "as_graph.txt";
    
    int verticeInicial; char algoritmo[10];
    printf("Informe vertice inicial de arvore: ");
    scanf("%d", &verticeInicial);
    printf("Informe algoritmo de busca: ");
    scanf("%s", algoritmo);

    if (!strcmp(algoritmo, "BFS") || !strcmp(algoritmo, "DFS"))
    {
        if (argc > 1) {
            // ./main meuarquivo.txt
            grafoMagico((char*)argv[1], verticeInicial, algoritmo);
        } else {
            grafoMagico(arquivo, verticeInicial, algoritmo);
        }
    } else {
        printf("Informe BFS ou DFS\n");
    }

    int diametro = calcula_diametro(arquivo);
    printf("Diametro de Grafo: %d", &diametro);
    
    return 0;
}