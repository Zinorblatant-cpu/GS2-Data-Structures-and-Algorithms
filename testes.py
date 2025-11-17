import subprocess
import re
import matplotlib.pyplot as plt
import os

# === CONFIGURAÇÕES ===
CODIGO_FONTE = "main.c"
EXECUTAVEL = "./main"
N_ITERACOES = 6          # reduzi para não gerar listas enormes demais
# Vamos usar crescimento exponencial: 10, 100, 1000, ..., 10^6
TAMANHOS = [10**i for i in range(1, N_ITERACOES + 1)]  # [10, 100, 1000, 10000, 100000, 1000000]

# === COMPILAÇÃO DO CÓDIGO C ===
print("Compilando main.c...")
try:
    subprocess.run(["gcc", "-std=c99", "-O2", "-o", EXECUTAVEL, CODIGO_FONTE], check=True)
    print("✅ Compilação concluída com sucesso!\n")
except subprocess.CalledProcessError:
    print("❌ Falha ao compilar o código C. Verifique se 'main.c' está no diretório.")
    exit(1)

# === COLETA DE DADOS ===
tamanhos = []
valores = []

print("Iniciando coleta de dados...\n")

for tamanho_atual in TAMANHOS:
    print(f"Executando para tamanho = {tamanho_atual}...")

    try:
        # Roda o EXECUTÁVEL C diretamente (sem 'python')
        resultado = subprocess.run(
            [EXECUTAVEL, str(tamanho_atual)],  # apenas o binário + argumento
            capture_output=True,
            text=True,
            check=True
        )
        saida = resultado.stdout

        # Extrai métrica
        match = re.search(r"Metrica:\s*([+-]?\d*\.?\d+)", saida)
        if match:
            valor = float(match.group(1))
            tamanhos.append(tamanho_atual)
            valores.append(valor)
            print(f"  → Valor coletado: {valor:.6f} s")
        else:
            print(f"  → ERRO: Métrica não encontrada na saída:\n{saida}")
            tamanhos.append(tamanho_atual)
            valores.append(0)

    except subprocess.CalledProcessError as e:
        print(f"  → ERRO ao executar {EXECUTAVEL}: {e}")
        print(f"stderr: {e.stderr}")
        tamanhos.append(tamanho_atual)
        valores.append(0)

# === GERAÇÃO DO GRÁFICO ===
if tamanhos and valores:
    plt.figure(figsize=(10, 6))
    plt.plot(tamanhos, valores, marker='o', linestyle='-', color='b')
    plt.title("Desempenho da operação swapNodes em lista encadeada")
    plt.xlabel("Tamanho da lista (N)")
    plt.ylabel("Tempo de execução (segundos)")
    plt.xscale('log')  # escala logarítmica no eixo X (porque os tamanhos crescem exponencialmente)
    plt.grid(True, which="both", ls="--", linewidth=0.5)
    plt.tight_layout()

    plt.savefig("grafico_resultado.png")
    print("\nGráfico salvo como 'grafico_resultado.png'")
    plt.show()
else:
    print("Nenhum dado válido coletado.")