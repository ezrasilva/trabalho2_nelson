# beecrowd 2018 - Olimpíadas de Natal
# Solução: ler blocos de 4 linhas até EOF e montar o quadro de medalhas.

import sys

lines = [l.rstrip('\n') for l in sys.stdin.read().splitlines()]
medals = {}

for i in range(0, len(lines), 4):
    if i + 3 >= len(lines):
        break
    # event = lines[i]  # descrição da prova (não usada)
    gold = lines[i + 1]
    silver = lines[i + 2]
    bronze = lines[i + 3]

    medals.setdefault(gold, [0, 0, 0])[0] += 1
    medals.setdefault(silver, [0, 0, 0])[1] += 1
    medals.setdefault(bronze, [0, 0, 0])[2] += 1

print('Quadro de Medalhas')
for country in sorted(medals.keys(), key=lambda c: (-medals[c][0], -medals[c][1], -medals[c][2], c)):
    g, s, b = medals[country]
    print(f"{country} {g} {s} {b}")
