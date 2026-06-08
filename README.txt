Trabalho 2 - Análise de Algoritmos

Conteúdo do pacote:

1. codigos/benchmark_ordenacao.cpp
   Código principal do experimento. Implementa:
   - Quicksort com pivô aleatório;
   - Quicksort com pivô no elemento do meio;
   - Heapsort recursivo;
   - Heapsort não-recursivo.

2. codigos/gera_graficos.py
   Script usado para gerar os gráficos a partir do CSV.

3. resultados/resultados_cenarios.csv
   Arquivo com os resultados dos testes nos seguintes cenários:
   - vetor aleatório;
   - vetor ordenado;
   - vetor inversamente ordenado;
   - vetor quase ordenado;
   - vetor com muitos elementos repetidos.

4. bee/
   Soluções dos desafios do beecrowd 2381, 2312 e 2018.

Como executar o benchmark:

cd trabalho2_cenarios
g++ -O2 -std=c++17 codigos/benchmark_ordenacao.cpp -o benchmark_ordenacao
./benchmark_ordenacao

Como gerar os gráficos:

python codigos/gera_graficos.py

Observação:
O código foi deixado simples e direto para facilitar a leitura e a defesa do trabalho.
