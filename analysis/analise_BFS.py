import pandas as pd


def analise_BFS(nome_entrada):
    try:
        arquivo_bfs = f'../results/{nome_entrada}/bfs_lista_saida.csv'
        df = pd.read_csv(arquivo_bfs, sep=';')

        maior_distancia = df['Nivel'].max()

        vertice_inicial = df.loc[df['Pai'] == 0, 'Vertice'].values[0]    
        vertice_longe = df.loc[df['Nivel'] == maior_distancia, 'Vertice'].values[0]

        print(f"--- Análise do Vértice {vertice_inicial} ---")
        print(f"Maior distância encontrada (Profundidade): {maior_distancia}")
        print(f"Exemplo de vértice nessa distância: {vertice_longe}")
        
        media_dist = df['Nivel'].mean()
        print(f"Média de distância a partir do {vertice_inicial}: {media_dist:.2f}")

    except Exception as e:
        print(f"Erro ao ler o arquivo: {e}")