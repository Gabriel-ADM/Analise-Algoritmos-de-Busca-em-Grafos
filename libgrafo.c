#include "libgrafo.h"

FILE *lerArquivo(char *nomeArquivo)
{
    FILE *arq = fopen(nomeArquivo, "r");
    if (arq == NULL)
    {
        printf("Erro ao ler arquivo\n");
        exit(1);
    }
    return arq;
}

FILE *criarArquivo(char *nomeArquivo)
{
    FILE *arq = fopen(nomeArquivo, "w");
    if (arq == NULL)
    {
        printf("Erro ao criar arquivo\n");
        exit(1);
    }
    return arq;
}

// Implementacao de pilha
Pilha* criarPilha(int tamanho){
    Pilha *pilha = malloc(sizeof(Pilha));
    pilha->tamanho = tamanho;
    pilha->topo =-1;
    pilha->elementos = malloc(tamanho * sizeof(int));
    return pilha;
}

void pushPilha(Pilha*pilha, int elemento){
    if (pilha->topo < pilha->tamanho -1 )
    {
        pilha->topo++;
        pilha->elementos[pilha->topo] = elemento;
    }
}

int popPilha(Pilha*pilha){
    if(pilha->topo >=0){
        int elemento = pilha->elementos[pilha->topo];
        pilha->topo--;
        return elemento;
    }
    return -1;
}

int pilhaVazia(Pilha*pilha){
    return pilha->topo == -1;
}

int liberaPilha(Pilha*pilha){
    free(pilha->elementos);
    free(pilha);
    return 0;
}

int getQtVertices(FILE *grafoFile)
{
    int qtVertices = 0;

    char strBuffer[256];
    fgets(strBuffer, sizeof(strBuffer), grafoFile);
    sscanf(strBuffer, "%d", &qtVertices);

    return qtVertices;
}

// Implementacao de fila (circular)
Fila* criarFila(int capacidade) {
    Fila *fila = malloc(sizeof(Fila));
    fila->capacidade = capacidade;
    fila->elementos = malloc(capacidade * sizeof(int));
    fila->inicio = 0;
    fila->fim = -1;
    fila->total = 0;
    return fila;
}

void enfileirar(Fila *fila, int elemento) {
    if (fila->total < fila->capacidade) {
        // O fim anda circularmente
        fila->fim = (fila->fim + 1) % fila->capacidade;
        fila->elementos[fila->fim] = elemento;
        fila->total++;
    }
}

int desinfileirar(Fila *fila) {
    if (fila->total > 0) {
        int elemento = fila->elementos[fila->inicio];
        // O inicio anda circularmente
        fila->inicio = (fila->inicio + 1) % fila->capacidade;
        fila->total--;
        return elemento;
    }
    return -1;
}

int filaVazia(Fila *f) {
    return f->total == 0;
}

void liberaFila(Fila *f) {
    free(f->elementos);
    free(f);
}

// Estrutura Auxiliar para arvore geradora
ArvoreGeradora* criarArvore(int n) {
    ArvoreGeradora *arvore = malloc(sizeof(ArvoreGeradora));
    arvore->qtVertices = n;
    arvore->pai = malloc(n * sizeof(int));
    arvore->nivel = malloc(n * sizeof(int));
    
    for (int i = 0; i < n; i++) {
        arvore->pai[i] = 0;    // 0 indica sem pai/raiz
        arvore->nivel[i] = -1; // -1 indica não visitado
    }
    return arvore;
}

void salvarArvore(ArvoreGeradora *arvore, char *nomeArquivo) {
    FILE *saida = criarArquivo(nomeArquivo);
    fprintf(saida, "Vertice;Pai;Nivel\n");
    for (int i = 0; i < arvore->qtVertices; i++) {
        // i+1 para imprimir 1..n
        fprintf(saida, "%d;%d;%d\n", i + 1, arvore->pai[i], arvore->nivel[i]);
    }
    fclose(saida);
}

void liberarArvore(ArvoreGeradora *arvore) {
    free(arvore->pai);
    free(arvore->nivel);
    free(arvore);
}

// Representacao por Lista de Adjacencia
GrafoLista* alocarGrafoLista(FILE *grafoFile)
{
    int qtVertices = getQtVertices(grafoFile);
    GrafoLista *grafo = malloc(sizeof(GrafoLista));
    
    grafo->qtVertices = qtVertices;
    grafo->qtArestas = 0;
    grafo->listaAdjacencia = malloc(qtVertices * sizeof(Vertice*));
    for (int i = 0; i < qtVertices; i++)
    {
        grafo->listaAdjacencia[i] = NULL;
    }

    return grafo;
}

void appendVertice(GrafoLista*grafo, int origem, int destino){
    Vertice *novoVertice = malloc(sizeof(Vertice));
    novoVertice->vertice = destino;
    novoVertice->proximo = grafo->listaAdjacencia[origem];
    // Atualiza o ponteiro para o novo vertice, fazendo com que ele seja o primeiro da lista
    // O ultimo tera valor NULL (pois foi inicializado na alocacao do grafo com next = NULL)
    grafo->listaAdjacencia[origem] = novoVertice;
}

void addVerticeLista(GrafoLista *grafo, int origem, int destino)
{
    // Valores decrementados para estarem de acordo com o array de vertices (0 a n-1)
    appendVertice(grafo, origem - 1, destino);
    appendVertice(grafo, destino - 1, origem);
    grafo->qtArestas++;
}

GrafoLista* loadGrafoLista(FILE *grafoFile)
{
    rewind(grafoFile); // Volta o ponteiro do arquivo para o inicio
    GrafoLista *grafo = alocarGrafoLista(grafoFile);
    int origem, destino;
    while (fscanf(grafoFile, "%d %d", &origem, &destino) != EOF)
    {
        addVerticeLista(grafo, origem, destino);
    }
    return grafo;
}

void liberaGrafoLista(GrafoLista* grafo) {
    if (grafo == NULL) return;

    for (int i = 0; i < grafo->qtVertices; i++) {
        Vertice *atual = grafo->listaAdjacencia[i];
        while (atual != NULL) {
            Vertice *temp = atual;
            atual = atual->proximo;
            free(temp);
        }
    }
    free(grafo->listaAdjacencia);
    free(grafo);                 
}

void grafoListaInfo(GrafoLista *grafo, char *arquivoSaida){
    FILE *saida = criarArquivo(arquivoSaida);
    fprintf(saida, "# n = %d\n", grafo->qtVertices);
    fprintf(saida, "# m = %d\n", grafo->qtArestas);

    for (int i = 0; i < grafo->qtVertices; i++)
    {
        int grau = 0;
        Vertice* verticeBuscado = grafo->listaAdjacencia[i];
        while (verticeBuscado != NULL)
        {
            grau++;
            verticeBuscado = verticeBuscado->proximo;
        }
        fprintf(saida, "%d %d\n", i+1, grau);
    }
    fclose(saida);
}

void grafoListaDFS(GrafoLista *grafo, int verticeInicial, char *arquivoSaida) {
    int n = grafo->qtVertices;
    
    ArvoreGeradora *arvore = criarArvore(n);
    int *visitados = calloc(n, sizeof(int)); 

    Pilha *pilha = criarPilha(n);
    pushPilha(pilha, verticeInicial);
    
    int idxInicial = verticeInicial - 1;
    visitados[idxInicial] = 1;
    arvore->nivel[idxInicial] = 0;
    
    while (!pilhaVazia(pilha)) {
        int u = popPilha(pilha);
        int idxU = u - 1;
        
        Vertice *adj = grafo->listaAdjacencia[idxU];
        while (adj != NULL) {
            int v = adj->vertice;
            int idxV = v - 1;
            
            if (visitados[idxV] == 0) {
                visitados[idxV] = 1;
                
                arvore->pai[idxV] = u;
                arvore->nivel[idxV] = arvore->nivel[idxU] + 1;
                
                pushPilha(pilha, v);
            }
            adj = adj->proximo;
        }
    }
    salvarArvore(arvore, arquivoSaida);
    liberarArvore(arvore);
    
    free(visitados);
    liberaPilha(pilha);
}

int grafoListaBFSDiametro(GrafoLista *grafo, int verticeInicial) {
    int n = grafo->qtVertices;
    
    int *visitados = calloc(n, sizeof(int));
    int *nivel = calloc(n, sizeof(int));

    Fila *fila = criarFila(n);
    enfileirar(fila, verticeInicial);
    
    int idxInicial = verticeInicial - 1;
    visitados[idxInicial] = 1;

    int diametro = 0;
    
    while (!filaVazia(fila)) {
        int u = desinfileirar(fila);
        int idxU = u - 1;
        
        if (nivel[idxU] > diametro) {
            diametro = nivel[idxU];
        }

        Vertice *adj = grafo->listaAdjacencia[idxU];
        while (adj != NULL) {
            int v = adj->vertice;
            int idxV = v - 1;
            
            if (visitados[idxV] == 0) {
                visitados[idxV] = 1;
                nivel[idxV] = nivel[idxU] + 1;
                enfileirar(fila, v);
            }
            adj = adj->proximo;
        }
    }

    free(visitados);
    liberaFila(fila);
    free(nivel);

    return diametro;
}

int calcula_diametro(char*nomeArquivo) {
    FILE *grafoFile = lerArquivo(nomeArquivo);
    GrafoLista *grafo = loadGrafoLista(grafoFile);
    fclose(grafoFile);
    int n = grafo->qtVertices;
    int maiorDiametro = 0;
    for (int i = 1; i <= n; i++)
    {
        int diametro_atual = grafoListaBFSDiametro(grafo, i);
        if (diametro_atual > maiorDiametro)
            maiorDiametro = diametro_atual;

        // acompanhar processamento
        if(i % 1000 == 0) printf("Processado: %d/%d | Maior atual: %d\r", i, n, maiorDiametro);
    }
    printf("\n\n=== Calculo de Diametro ===\n");
    printf("Diametro do Grafo: %d\n", maiorDiametro);

    liberaGrafoLista(grafo);
    return maiorDiametro;
}

void grafoListaBFS(GrafoLista *grafo, int verticeInicial, char *arquivoSaida) {
    int n = grafo->qtVertices;
    
    ArvoreGeradora *arvore = criarArvore(n);
    int *visitados = calloc(n, sizeof(int)); 

    Fila *fila = criarFila(n);
    enfileirar(fila, verticeInicial);
    
    int idxInicial = verticeInicial - 1;
    visitados[idxInicial] = 1;
    arvore->nivel[idxInicial] = 0;
    
    while (!filaVazia(fila)) {
        int u = desinfileirar(fila);
        int idxU = u - 1;
        
        Vertice *adj = grafo->listaAdjacencia[idxU];
        while (adj != NULL) {
            int v = adj->vertice;
            int idxV = v - 1;
            
            if (visitados[idxV] == 0) {
                visitados[idxV] = 1;
                
                arvore->pai[idxV] = u;
                arvore->nivel[idxV] = arvore->nivel[idxU] + 1;
                
                enfileirar(fila, v);
            }
            adj = adj->proximo;
        }
    }

    salvarArvore(arvore, arquivoSaida);
    liberarArvore(arvore);
    
    free(visitados);
    liberaFila(fila);
}

void componentesConexosLista(GrafoLista *grafo, char*arquivoSaida) {
    int n = grafo->qtVertices;
    int *componente = malloc(n * sizeof(int)); // Armazena o valor do componente de cada vertice
    
    // nao visitados
    for (int i = 0; i < n; i++) {
        componente[i] = 0;
    }

    int idComponente = 0;
    Fila *fila = criarFila(n);

    for (int i = 0; i < n; i++) {
        if (componente[i] == 0) {
            idComponente++;
            componente[i] = idComponente;
            
            // Inicia BFS a partir daqui para achar todos do mesmo grupo
            enfileirar(fila, i + 1);

            while (!filaVazia(fila)) {
                int u = desinfileirar(fila);
                int uIdx = u - 1;
                
                Vertice *adj = grafo->listaAdjacencia[uIdx];
                while (adj != NULL) {
                    int v = adj->vertice;
                    int vIdx = v - 1;
                    
                    if (componente[vIdx] == 0) {
                        componente[vIdx] = idComponente;
                        enfileirar(fila, v);
                    }
                    adj = adj->proximo;
                }
            }
        }
    }
    liberaFila(fila);

    FILE *saida = criarArquivo(arquivoSaida);
    fprintf(saida, "idComponente;Tamanho;Vertices\n");
    // Para cada componente encontrado listar os vertices e tamanho
    int maiorTamanho = -1;
    int menorTamanho = n + 1;
    
    for (int c = 1; c <= idComponente; c++) {
        int tamanhoAtual = 0;
        for (int v = 0; v < n; v++) {
            if (componente[v] == c) {
                tamanhoAtual++;
            }
        }
        fprintf(saida, "%d; %d;", c, tamanhoAtual);
        tamanhoAtual = 0;
        for (int v = 0; v < n; v++) {
            if (componente[v] == c) {
                fprintf(saida, " %d", v + 1);
                tamanhoAtual++;
            }
        }
        fprintf(saida, "\n");
        
        if (tamanhoAtual > maiorTamanho) maiorTamanho = tamanhoAtual;
        if (tamanhoAtual < menorTamanho) menorTamanho = tamanhoAtual;
    }
    printf("\n[Relatorio Componentes - Lista]\n");
    printf("Total Componentes: %d\n", idComponente);
    printf("Maior componente: %d vertices\n", maiorTamanho);
    printf("Menor componente: %d vertices\n", menorTamanho);
    printf("Lista detalhada salva em: %s\n", arquivoSaida);
    printf("----------------------------------------------\n");

    fclose(saida);
    free(componente);
}

// Representacao por Matriz de Adjacencia
GrafoMatriz* alocarGrafoMatriz(FILE *grafoFile)
{
    int qtVertices = getQtVertices(grafoFile);
    GrafoMatriz *grafo = malloc(sizeof(GrafoMatriz));
    
    grafo->qtVertices = qtVertices;
    grafo->qtArestas = 0;
    grafo->matrizAdjacencia = malloc((qtVertices) * sizeof(unsigned char *));
    for (int i = 0; i < qtVertices; i++)
    {
        grafo->matrizAdjacencia[i] = malloc((qtVertices) * sizeof(unsigned char));
        for (int j = 0; j < qtVertices; j++)
        {
            grafo->matrizAdjacencia[i][j] = 0;
        }
    }

    return grafo;
}

void addArestaMatriz(GrafoMatriz *grafo, int origem, int destino)
{
    origem--; destino--;
    grafo->matrizAdjacencia[origem][destino] = 1;
    grafo->matrizAdjacencia[destino][origem] = 1;
    grafo->qtArestas++;
}

GrafoMatriz* loadGrafoMatriz(FILE *grafoFile)
{
    rewind(grafoFile);
    GrafoMatriz *grafo = alocarGrafoMatriz(grafoFile);
    int origem, destino;
    while (fscanf(grafoFile, "%d %d", &origem, &destino) != EOF)
    {
        addArestaMatriz(grafo, origem, destino);
    }
    return grafo;
}

void liberaGrafoMatriz(GrafoMatriz* grafo) {
    if (grafo == NULL) return;

    for (int i = 0; i < grafo->qtVertices; i++) {
        free(grafo->matrizAdjacencia[i]);
    }
    
    free(grafo->matrizAdjacencia);
    
    free(grafo);
}

void grafoMatrizInfo(GrafoMatriz *grafo, char *arquivoSaida){
    FILE *saida = criarArquivo(arquivoSaida);
    fprintf(saida, "# n = %d\n", grafo->qtVertices);
    fprintf(saida, "# m = %d\n", grafo->qtArestas);
    for (int i = 0; i < grafo->qtVertices; i++)
    {
        int grau = 0;
        for (int j = 0; j < grafo->qtVertices; j++)
        {
            if (grafo->matrizAdjacencia[i][j] == 1)
            {
                grau++;
            }
        }
        fprintf(saida, "%d %d\n", i+1, grau);
    }
    fclose(saida);
}

void grafoMatrizDFS(GrafoMatriz *grafo, int verticeInicial, char *arquivoSaida) {
    int n = grafo->qtVertices;
    
    ArvoreGeradora *arvore = criarArvore(n);
    int *visitados = calloc(n, sizeof(int));

    Pilha *pilha = criarPilha(n);
    pushPilha(pilha, verticeInicial);
    
    int idxInicial = verticeInicial - 1;
    visitados[idxInicial] = 1;
    arvore->nivel[idxInicial] = 0;

    while (!pilhaVazia(pilha)) {
        int atual = popPilha(pilha); 
        int idxAtual = atual - 1;

        for (int idxV = 0; idxV < n; idxV++) {
            // Se existe aresta (1) E o vizinho nao foi visitado
            if (grafo->matrizAdjacencia[idxAtual][idxV] == 1 && visitados[idxV] == 0) {
                visitados[idxV] = 1;
                
                arvore->pai[idxV] = atual;
                arvore->nivel[idxV] = arvore->nivel[idxAtual] + 1;
                
                pushPilha(pilha, idxV + 1);
            }
        }
    }
    salvarArvore(arvore, arquivoSaida);
    liberarArvore(arvore);
    
    free(visitados);
    liberaPilha(pilha);
}

void grafoMatrizBFS(GrafoMatriz *grafo, int verticeInicial, char *arquivoSaida) {
    int n = grafo->qtVertices;
    
    ArvoreGeradora *arvore = criarArvore(n);
    
    int *visitados = calloc(n, sizeof(int));

    Fila *fila = criarFila(n);
    enfileirar(fila, verticeInicial);
    
    int idxInicial = verticeInicial - 1;
    visitados[idxInicial] = 1;
    arvore->nivel[idxInicial] = 0;

    while (!filaVazia(fila)) {
        int atual = desinfileirar(fila);
        int idxAtual = atual - 1;

        for (int idxV = 0; idxV < n; idxV++) {
            // Se existe conexão E nao visitado
            if (grafo->matrizAdjacencia[idxAtual][idxV] == 1 && visitados[idxV] == 0) {
                
                visitados[idxV] = 1;
                
                arvore->pai[idxV] = atual;
                arvore->nivel[idxV] = arvore->nivel[idxAtual] + 1;
                
                enfileirar(fila, idxV + 1);
            }
        }
    }
    salvarArvore(arvore, arquivoSaida);
    liberarArvore(arvore);

    free(visitados);
    liberaFila(fila);
}

void componentesConexosMatriz(GrafoMatriz *grafo, char*arquivoSaida) {
    int n = grafo->qtVertices;
    int *componente = calloc(n, sizeof(int)); 
    
    for (int i = 0; i < n; i++) componente[i] = 0;

    int idComponente = 0;
    Fila *fila = criarFila(n);

    for (int i = 0; i < n; i++) {
        if (componente[i] == 0) {
            idComponente++;
            componente[i] = idComponente;
            
            enfileirar(fila, i + 1);

            while (!filaVazia(fila)) {
                int atual = desinfileirar(fila);
                int idxAtual = atual - 1;
                
                for (int vIdx = 0; vIdx < n; vIdx++) {
                    if (grafo->matrizAdjacencia[idxAtual][vIdx] == 1 && componente[vIdx] == 0) {
                        componente[vIdx] = idComponente;
                        enfileirar(fila, vIdx + 1);
                    }
                }
            }
        }
    }
    liberaFila(fila);

    FILE *saida = criarArquivo(arquivoSaida);
    fprintf(saida, "idComponente;Tamanho;Vertices\n");
    int maiorTamanho = 0;
    int menorTamanho = n + 1;

    for (int c = 1; c <= idComponente; c++) {
        int tamanhoAtual = 0;
        
        for (int v = 0; v < n; v++) {
            if (componente[v] == c) {
                tamanhoAtual++;
            }
        }
        fprintf(saida, "%d; %d;", c, tamanhoAtual);
        for (int v = 0; v < n; v++) {
            if (componente[v] == c) {
                fprintf(saida, " %d", v + 1);
            }
        }
        fprintf(saida, "\n");

        if (tamanhoAtual > maiorTamanho) maiorTamanho = tamanhoAtual;
        if (tamanhoAtual < menorTamanho) menorTamanho = tamanhoAtual;
    }
    printf("[Relatorio Componentes - Matriz]\n");
    printf("Total Componentes: %d\n", idComponente);
    printf("Maior componente: %d vertices\n", maiorTamanho);
    printf("Menor componente: %d vertices\n", menorTamanho);
    printf("Lista detalhada salva em: %s\n", arquivoSaida);
    printf("----------------------------------------------\n");

    fclose(saida);
    free(componente);
}