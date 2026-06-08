# beecrowd 2381 - Lista de Chamada
# Solução: ordenar os nomes e imprimir o K-ésimo nome.

n, k = map(int, input().split())
nomes = [input().strip() for _ in range(n)]
nomes.sort()
print(nomes[k - 1])
