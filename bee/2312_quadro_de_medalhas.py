# beecrowd 2312 - Quadro de Medalhas
# Solução: ordenar por ouro, prata e bronze em ordem decrescente; nome em ordem crescente.

n = int(input())
paises = []

for _ in range(n):
    nome, ouro, prata, bronze = input().split()
    paises.append((nome, int(ouro), int(prata), int(bronze)))

paises.sort(key=lambda p: (-p[1], -p[2], -p[3], p[0]))

for nome, ouro, prata, bronze in paises:
    print(nome, ouro, prata, bronze)
