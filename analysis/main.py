from analise_graus import gerar_grafico
from analise_BFS import analise_BFS

def main():
    entrada_processamento = input("Digite nome de arquivo de entrada sem extensão (as_graph):")
    analise_BFS(entrada_processamento)
    gerar_grafico(entrada_processamento)
    
if __name__ == '__main__':
    main()