#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>

using namespace std;

struct Contador {
    long long comparacoes = 0;
    long long trocas = 0;
};

void trocar(vector<int>& v, int i, int j, Contador& c) {
    swap(v[i], v[j]);
    c.trocas++;
}

int particionar(vector<int>& v, int inicio, int fim, Contador& c, const string& tipoPivo, mt19937& gen) {
    int posPivo;

    if (tipoPivo == "aleatorio") {
        uniform_int_distribution<int> dist(inicio, fim);
        posPivo = dist(gen);
    } else {
        posPivo = (inicio + fim) / 2;
    }

    int pivo = v[posPivo];
    int i = inicio - 1;
    int j = fim + 1;

    while (true) {
        do {
            i++;
            c.comparacoes++;
        } while (v[i] < pivo);

        do {
            j--;
            c.comparacoes++;
        } while (v[j] > pivo);

        if (i >= j) return j;
        trocar(v, i, j, c);
    }
}

void quicksort(vector<int>& v, int inicio, int fim, Contador& c, const string& tipoPivo, mt19937& gen) {
    if (inicio < fim) {
        int meio = particionar(v, inicio, fim, c, tipoPivo, gen);
        quicksort(v, inicio, meio, c, tipoPivo, gen);
        quicksort(v, meio + 1, fim, c, tipoPivo, gen);
    }
}

Contador quicksortPivoAleatorio(vector<int>& v) {
    Contador c;
    mt19937 gen(123);
    quicksort(v, 0, (int)v.size() - 1, c, "aleatorio", gen);
    return c;
}

Contador quicksortPivoMeio(vector<int>& v) {
    Contador c;
    mt19937 gen(123);
    quicksort(v, 0, (int)v.size() - 1, c, "meio", gen);
    return c;
}

void descerHeapRecursivo(vector<int>& v, int tamanho, int raiz, Contador& c) {
    int maior = raiz;
    int esquerda = 2 * raiz + 1;
    int direita = 2 * raiz + 2;

    if (esquerda < tamanho) {
        c.comparacoes++;
        if (v[esquerda] > v[maior]) maior = esquerda;
    }

    if (direita < tamanho) {
        c.comparacoes++;
        if (v[direita] > v[maior]) maior = direita;
    }

    if (maior != raiz) {
        trocar(v, raiz, maior, c);
        descerHeapRecursivo(v, tamanho, maior, c);
    }
}

Contador heapsortRecursivo(vector<int>& v) {
    Contador c;
    int n = (int)v.size();

    for (int i = n / 2 - 1; i >= 0; i--) {
        descerHeapRecursivo(v, n, i, c);
    }

    for (int fim = n - 1; fim > 0; fim--) {
        trocar(v, 0, fim, c);
        descerHeapRecursivo(v, fim, 0, c);
    }

    return c;
}

void descerHeapIterativo(vector<int>& v, int tamanho, int raiz, Contador& c) {
    while (true) {
        int maior = raiz;
        int esquerda = 2 * raiz + 1;
        int direita = 2 * raiz + 2;

        if (esquerda < tamanho) {
            c.comparacoes++;
            if (v[esquerda] > v[maior]) maior = esquerda;
        }

        if (direita < tamanho) {
            c.comparacoes++;
            if (v[direita] > v[maior]) maior = direita;
        }

        if (maior == raiz) break;

        trocar(v, raiz, maior, c);
        raiz = maior;
    }
}

Contador heapsortNaoRecursivo(vector<int>& v) {
    Contador c;
    int n = (int)v.size();

    for (int i = n / 2 - 1; i >= 0; i--) {
        descerHeapIterativo(v, n, i, c);
    }

    for (int fim = n - 1; fim > 0; fim--) {
        trocar(v, 0, fim, c);
        descerHeapIterativo(v, fim, 0, c);
    }

    return c;
}

vector<int> gerarVetor(int n, const string& cenario) {
    vector<int> v(n);
    mt19937 gen(42 + n);

    if (cenario == "aleatorio") {
        uniform_int_distribution<int> dist(0, n * 10);
        for (int& x : v) x = dist(gen);
    } else if (cenario == "ordenado") {
        for (int i = 0; i < n; i++) v[i] = i;
    } else if (cenario == "inversamente_ordenado") {
        for (int i = 0; i < n; i++) v[i] = n - i;
    } else if (cenario == "quase_ordenado") {
        for (int i = 0; i < n; i++) v[i] = i;
        uniform_int_distribution<int> dist(0, n - 1);
        int qtdTrocas = max(1, n / 100);
        for (int k = 0; k < qtdTrocas; k++) {
            swap(v[dist(gen)], v[dist(gen)]);
        }
    } else if (cenario == "muitos_repetidos") {
        uniform_int_distribution<int> dist(0, 50);
        for (int& x : v) x = dist(gen);
    }

    return v;
}

int main() {
    vector<int> tamanhos = {100, 1000, 10000, 100000, 1000000};
    vector<string> cenarios = {
        "aleatorio",
        "ordenado",
        "inversamente_ordenado",
        "quase_ordenado",
        "muitos_repetidos"
    };

    ofstream csv("resultados/resultados_cenarios.csv");
    csv << "cenario,tamanho,algoritmo,tempo_segundos,comparacoes,trocas\n";

    for (const string& cenario : cenarios) {
        for (int n : tamanhos) {
            vector<int> entrada = gerarVetor(n, cenario);
            cout << "Cenario: " << cenario << " | n = " << n << "\n";

            vector<pair<string, Contador(*)(vector<int>&)>> algoritmos = {
                {"Quicksort pivo aleatorio", quicksortPivoAleatorio},
                {"Quicksort pivo do meio", quicksortPivoMeio},
                {"Heapsort recursivo", heapsortRecursivo},
                {"Heapsort nao-recursivo", heapsortNaoRecursivo}
            };

            for (auto& alg : algoritmos) {
                vector<int> v = entrada;

                auto inicio = chrono::high_resolution_clock::now();
                Contador c = alg.second(v);
                auto fim = chrono::high_resolution_clock::now();

                double tempo = chrono::duration<double>(fim - inicio).count();

                if (!is_sorted(v.begin(), v.end())) {
                    cerr << "Erro: " << alg.first << " nao ordenou corretamente.\n";
                    return 1;
                }

                csv << cenario << ',' << n << ',' << alg.first << ','
                    << tempo << ',' << c.comparacoes << ',' << c.trocas << "\n";

                cout << "  " << alg.first << ": " << tempo << "s\n";
            }
        }
    }

    cout << "\nResultados salvos em resultados/resultados_cenarios.csv\n";
    return 0;
}
