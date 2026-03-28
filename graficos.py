import subprocess
import os
import re
import matplotlib.pyplot as plt
import numpy as np

def executar_cpp_e_capturar():
    # Detecta automaticamente o nome do executável
    executavel = "avaliacao_mochila.exe" if os.name == 'nt' else "./avaliacao_mochila"
    
    if not os.path.exists(executavel):
        print(f"Erro: O executável '{executavel}' não foi encontrado na pasta.")
        return None
        
    print(f"Executando {executavel} (Isso pode levar alguns segundos)...")
    resultado = subprocess.run([executavel], capture_output=True, text=True)
    return resultado.stdout

def plotar_graficos(saida_texto):
    labels_instancias = []
    
    # Listas para guardar os tempos
    tempos_guloso, tempos_pd, tempos_fb = [], [], []
    # Listas para guardar os valores/resultados obtidos
    valores_guloso, valores_pd, valores_fb = [], [], []
    
    linhas = saida_texto.split('\n')
    
    for linha in linhas:
        if "Capacidade:" in linha and "Itens:" in linha:
            match = re.search(r"Capacidade:\s*(\d+)\s*\|\s*Itens:\s*(\d+)", linha)
            if match:
                q, n = match.groups()
                labels_instancias.append(f"N={n}\nQ={q}")
                
        elif "Guloso" in linha and "Tempo Medio" in linha:
            match = re.search(r"Resultado:\s*(\d+).*Tempo Medio:\s*([0-9.]+)", linha)
            if match: 
                valores_guloso.append(int(match.group(1)))
                tempos_guloso.append(float(match.group(2)))
            
        elif "Bottom Up" in linha and "Tempo Medio" in linha:
            match = re.search(r"Resultado:\s*(\d+).*Tempo Medio:\s*([0-9.]+)", linha)
            if match: 
                valores_pd.append(int(match.group(1)))
                tempos_pd.append(float(match.group(2)))
            
        elif "Forca Bruta" in linha:
            if "Ignorado" in linha:
                tempos_fb.append(None)
                valores_fb.append(None)
            else:
                match = re.search(r"Resultado:\s*(\d+).*Tempo Medio:\s*([0-9.]+)", linha)
                if match: 
                    valores_fb.append(int(match.group(1)))
                    tempos_fb.append(float(match.group(2)))

    if not labels_instancias:
        print("Nenhum dado encontrado. Verifique a saída do seu programa C++.")
        return

    plt.figure(figsize=(13, 8))
    x_pos = np.arange(len(labels_instancias))
    
    # Plota as linhas de tempo
    plt.plot(x_pos, tempos_guloso, marker='o', color='green', linewidth=2, label='Guloso')
    plt.plot(x_pos, tempos_pd, marker='s', color='blue', linewidth=2, label='Bottom-Up')
    
    x_fb = [i for i, t in enumerate(tempos_fb) if t is not None]
    y_fb = [t for t in tempos_fb if t is not None]
    plt.plot(x_fb, y_fb, marker='^', color='red', linewidth=2, linestyle='--', label='Força Bruta')

    # --- Adicionando os Valores no Gráfico ---
    # Valores do Guloso (Verdes, deslocados para baixo)
    for i, val in enumerate(valores_guloso):
        plt.annotate(f"{val}", (x_pos[i], tempos_guloso[i]), 
                     textcoords="offset points", xytext=(0, -15), 
                     ha='center', fontsize=9, color='green', weight='bold')
        
    # Valores do Bottom-Up (Azuis, deslocados para cima)
    for i, val in enumerate(valores_pd):
        plt.annotate(f"{val}", (x_pos[i], tempos_pd[i]), 
                     textcoords="offset points", xytext=(0, 10), 
                     ha='center', fontsize=9, color='blue', weight='bold')
        
    # Valores da Força Bruta (Vermelhos, deslocados para a direita)
    for i_x, val in zip(x_fb, [v for v in valores_fb if v is not None]):
        plt.annotate(f"{val}", (i_x, tempos_fb[i_x]), 
                     textcoords="offset points", xytext=(15, 0), 
                     ha='left', fontsize=9, color='red', weight='bold')

    # Configurações do gráfico
    plt.yscale('log')
    plt.xticks(x_pos, labels_instancias)
    plt.title('Tempo de Execução e Valor da Solução Obtida - Mochila 0-1', fontsize=14, fontweight='bold')
    plt.xlabel('Instâncias (Tamanho N e Capacidade Q)', fontsize=12)
    plt.ylabel('Tempo Médio (segundos) - Escala Logarítmica', fontsize=12)
    
    plt.grid(True, which="both", ls="--", alpha=0.5)
    plt.legend(fontsize=11, loc='upper left')
    plt.tight_layout()
    
    # Salva e exibe
    plt.savefig("grafico.png", dpi=300)
    print("Gráfico salvo como 'grafico.png'!")
    plt.show()

if __name__ == "__main__":
    saida = executar_cpp_e_capturar()
    if saida:
        plotar_graficos(saida)