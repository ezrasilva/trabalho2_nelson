from pathlib import Path

import matplotlib.pyplot as plt
import pandas as pd

ARQUIVO = Path("resultados/resultados_cenarios.csv")
PASTA_FIGURAS = Path("figuras")
PASTA_FIGURAS.mkdir(exist_ok=True)

NOMES_CENARIOS = {
    "aleatorio": "vetor aleatorio",
    "ordenado": "vetor ordenado",
    "inversamente_ordenado": "vetor inversamente ordenado",
    "quase_ordenado": "vetor quase ordenado",
    "muitos_repetidos": "vetor com muitos repetidos",
}

NOMES_ARQUIVOS = {
    "aleatorio": "tempo_aleatorio.png",
    "ordenado": "tempo_ordenado.png",
    "inversamente_ordenado": "tempo_inversamente_ordenado.png",
    "quase_ordenado": "tempo_quase_ordenado.png",
    "muitos_repetidos": "tempo_muitos_repetidos.png",
}


def grafico_tempo_por_cenario(df):
    for cenario, titulo in NOMES_CENARIOS.items():
        dados = df[df["cenario"] == cenario]

        plt.figure(figsize=(7.2, 4.8))
        for algoritmo, grupo in dados.groupby("algoritmo"):
            grupo = grupo.sort_values("tamanho")
            plt.plot(grupo["tamanho"], grupo["tempo_segundos"], marker="o", linewidth=2, label=algoritmo)

        plt.xscale("log")
        plt.yscale("log")
        plt.xlabel("Numero de elementos")
        plt.ylabel("Tempo de execucao (s)")
        plt.title(f"Tempo de execucao - {titulo}")
        plt.grid(True, which="both", linestyle="--", linewidth=0.5, alpha=0.6)
        plt.legend(fontsize=8)
        plt.tight_layout()
        plt.savefig(PASTA_FIGURAS / NOMES_ARQUIVOS[cenario], dpi=200)
        plt.close()


def grafico_geral(df):
    # Mostra a tendencia geral usando a media dos cinco cenarios.
    media = (
        df.groupby(["tamanho", "algoritmo"], as_index=False)["tempo_segundos"]
        .mean()
        .sort_values("tamanho")
    )

    plt.figure(figsize=(7.2, 4.8))
    for algoritmo, grupo in media.groupby("algoritmo"):
        plt.plot(grupo["tamanho"], grupo["tempo_segundos"], marker="o", linewidth=2, label=algoritmo)

    plt.xscale("log")
    plt.yscale("log")
    plt.xlabel("Numero de elementos")
    plt.ylabel("Tempo medio (s)")
    plt.title("Tempo medio considerando todos os cenarios")
    plt.grid(True, which="both", linestyle="--", linewidth=0.5, alpha=0.6)
    plt.legend(fontsize=8)
    plt.tight_layout()
    plt.savefig(PASTA_FIGURAS / "tempo_medio_todos_cenarios.png", dpi=200)
    plt.close()


def grafico_operacoes(df, coluna, nome_arquivo, titulo, eixo_y):
    media = (
        df.groupby(["tamanho", "algoritmo"], as_index=False)[coluna]
        .mean()
        .sort_values("tamanho")
    )

    plt.figure(figsize=(7.2, 4.8))
    for algoritmo, grupo in media.groupby("algoritmo"):
        plt.plot(grupo["tamanho"], grupo[coluna], marker="o", linewidth=2, label=algoritmo)

    plt.xscale("log")
    plt.yscale("log")
    plt.xlabel("Numero de elementos")
    plt.ylabel(eixo_y)
    plt.title(titulo)
    plt.grid(True, which="both", linestyle="--", linewidth=0.5, alpha=0.6)
    plt.legend(fontsize=8)
    plt.tight_layout()
    plt.savefig(PASTA_FIGURAS / nome_arquivo, dpi=200)
    plt.close()


def main():
    df = pd.read_csv(ARQUIVO)
    grafico_tempo_por_cenario(df)
    grafico_geral(df)
    grafico_operacoes(df, "comparacoes", "comparacoes_media.png", "Media de comparacoes", "Comparacoes")
    grafico_operacoes(df, "trocas", "trocas_media.png", "Media de trocas", "Trocas")


if __name__ == "__main__":
    main()
