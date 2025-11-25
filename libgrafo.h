#ifndef LIBGRAFO_H
#define LIBGRAFO_H

#include <stdio.h>
#include <stdlib.h>

// Utilitarios de Arquivo
FILE *lerArquivo(char *nomeArquivo);
FILE *criarArquivo(char *nomeArquivo);
int getQtVertices(FILE *grafoFile);

// Implementacao de pilha
typedef struct Pilha {
    int topo;
    int *elementos;
    int tamanho;
} Pilha;

Pilha* criarPilha(int tamanho);
void pushPilha(Pilha* pilha, int elemento);
int popPilha(Pilha* pilha);
int pilhaVazia(Pilha* pilha);
int liberaPilha(Pilha* pilha);

// Implementacao de fila (circular)
typedef struct Fila {
    int capacidade;
    int *elementos;
    int inicio;
    int fim;
    int total;
} Fila;

Fila* criarFila(int capacidade);
void enfileirar(Fila *fila, int elemento);
int desinfileirar(Fila *fila);
int filaVazia(Fila *f);
void liberaFila(Fila *f);

// Estrutura Auxiliar para Arvore Geradora
typedef struct ArvoreGeradora {
    int *pai;
    int *nivel;
    int qtVertices;
} ArvoreGeradora;

ArvoreGeradora* criarArvore(int n);
void salvarArvore(ArvoreGeradora *arvore, char *nomeArquivo);
void liberarArvore(ArvoreGeradora *arvore);

// Representacao por Lista de Adjacencia
typedef struct Vertice {
    int vertice;
    struct Vertice *proximo;
} Vertice;

typedef struct GrafoLista {
    int qtVertices;
    int qtArestas;
    Vertice **listaAdjacencia;
} GrafoLista;

GrafoLista* alocarGrafoLista(FILE *grafoFile);
void appendVertice(GrafoLista* grafo, int origem, int destino);
void addVerticeLista(GrafoLista *grafo, int origem, int destino);
GrafoLista* loadGrafoLista(FILE *grafoFile);
void grafoListaInfo(GrafoLista *grafo, char *arquivoSaida);
void grafoListaDFS(GrafoLista *grafo, int verticeInicial, char *arquivoSaida);
int grafoListaBFSDiametro(GrafoLista *grafo, int verticeInicial);
int calculaDiametro(char *nomeArquivo);
void grafoListaBFS(GrafoLista *grafo, int verticeInicial, char *arquivoSaida);
void componentesConexosLista(GrafoLista *grafo, char*arquivoSaida);

// Representacao por Matriz de Adjacencia
typedef struct GrafoMatriz {
    int qtVertices;
    int qtArestas;
    unsigned char **matrizAdjacencia;
} GrafoMatriz;

GrafoMatriz* alocarGrafoMatriz(FILE *grafoFile);
void addArestaMatriz(GrafoMatriz *grafo, int origem, int destino);
GrafoMatriz* loadGrafoMatriz(FILE *grafoFile);
void grafoMatrizInfo(GrafoMatriz *grafo, char *arquivoSaida);
void grafoMatrizDFS(GrafoMatriz *grafo, int verticeInicial, char *arquivoSaida);
void grafoMatrizBFS(GrafoMatriz *grafo, int verticeInicial, char *arquivoSaida);
void componentesConexosMatriz(GrafoMatriz *grafo, char*arquivoSaida);

void liberaGrafoLista(GrafoLista *grafo);
void liberaGrafoMatriz(GrafoMatriz* grafo);

#endif