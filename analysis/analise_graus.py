import pandas as pd
import matplotlib.pyplot as plt

def carregar_dados_grafo(caminho_arquivo):
    try:
        with open(caminho_arquivo, 'r') as arq:
            linha_n = arq.readline().strip()
            linha_m = arq.readline().strip()
            
            n = int(linha_n.split('=')[1].strip())
            m = int(linha_m.split('=')[1].strip())

        # skiprows=2: Pula as duas linhas 
        df = pd.read_csv(
            caminho_arquivo, 
            sep=' ', 
            skiprows=2, 
            names=['Vertice', 'Grau']
        )
        return n, m, df

    except FileNotFoundError:
        print(f"Erro: O arquivo '{caminho_arquivo}' não foi encontrado.")
        return None, None, None
    except Exception as e:
        print(f"Erro ao processar o arquivo: {e}")
        return None, None, None


def gerar_grafico(nome_entrada):
    arquivo_alvo = f'../results/{nome_entrada}/saida_lista.txt' 

    n_vertices, n_arestas, df_graus = carregar_dados_grafo(arquivo_alvo)

    if df_graus is not None:
        print("-" * 40)
        print(f"Total de Vértices (n): {n_vertices}")
        print(f"Total de Arestas (m):  {n_arestas}")
        
        print("-" * 40)
        print(df_graus.head())

        max_grau = df_graus['Grau'].max()
        min_grau = df_graus['Grau'].min()
        vertice_max = df_graus.loc[df_graus['Grau'] == max_grau, 'Vertice'].iloc[0]
        vertice_min = df_graus.loc[df_graus['Grau'] == min_grau, 'Vertice'].iloc[0]
        print("-" * 40)
        print(f"Vértice de maior grau: {vertice_max} (Grau: {max_grau})")
        print(f"Vértice de menor grau: {vertice_min} (Grau: {min_grau})")


    if df_graus is not None:
        plt.figure(figsize=(10, 6))
        
        # bins=50 é a "resolução" das barras
        plt.hist(df_graus['Grau'], bins=50, color='#4C72B0', edgecolor='black', log=True)
        
        plt.title('Distribuição de Graus dos Vértices')
        plt.xlabel('Graus de Vértices')
        plt.ylabel('Frequência de Vértices')
        plt.grid(axis='y', alpha=0.5, linestyle='--')
        
        plt.savefig('grafico_distribuicao_graus.png')
        plt.show()
        
        print("Gráfico salvo como 'grafico_distribuicao_graus.png'")