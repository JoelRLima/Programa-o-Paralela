#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Aloca matriz MxN
double** aloca_matriz(int M, int N) {
    double** A = (double**)malloc(M * sizeof(double*));
    for (int i = 0; i < M; i++)
        A[i] = (double*)malloc(N * sizeof(double));
    return A;
}

// Inicializa matriz e vetor
void inicializa(double** A, double* x, int M, int N) {
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            A[i][j] = 1.0;
    for (int j = 0; j < N; j++)
        x[j] = 1.0;
}

// Multiplicação MxV - acesso por linha
void mxv_linha(double** A, double* x, double* y, int M, int N) {
    for (int i = 0; i < M; i++) {
        y[i] = 0.0;
        for (int j = 0; j < N; j++)
            y[i] += A[i][j] * x[j];
    }
}

// Multiplicação MxV - acesso por coluna
void mxv_coluna(double** A, double* x, double* y, int M, int N) {
    for (int i = 0; i < M; i++)
        y[i] = 0.0;
    for (int j = 0; j < N; j++)
        for (int i = 0; i < M; i++)
            y[i] += A[i][j] * x[j];
}

// Calcula tempo real decorrido (em segundos)
double tempo_execucao(void (*f)(double**, double*, double*, int, int), double** A, double* x, double* y, int M, int N) {
    struct timespec ini, fim;
    clock_gettime(CLOCK_MONOTONIC, &ini);

    f(A, x, y, M, N);

    clock_gettime(CLOCK_MONOTONIC, &fim);
    double seg = fim.tv_sec - ini.tv_sec;
    double nseg = fim.tv_nsec - ini.tv_nsec;
    return seg + nseg / 1e9;
}

// Função de comparação para qsort
int compara_double(const void* a, const void* b) {
    double da = *(double*)a;
    double db = *(double*)b;
    if (da < db) return -1;
    else if (da > db) return 1;
    else return 0;
}

// Executa teste para tamanho N várias vezes e imprime a mediana
void executa_teste_com_mediana(int N, int repeticoes) {
    double* tempos_linha = (double*)malloc(repeticoes * sizeof(double));
    double* tempos_coluna = (double*)malloc(repeticoes * sizeof(double));

    for (int r = 0; r < repeticoes; r++) {
        double** A = aloca_matriz(N, N);
        double* x = (double*)malloc(N * sizeof(double));
        double* y = (double*)malloc(N * sizeof(double));

        inicializa(A, x, N, N);

        tempos_linha[r] = tempo_execucao(mxv_linha, A, x, y, N, N);
        tempos_coluna[r] = tempo_execucao(mxv_coluna, A, x, y, N, N);

        for (int i = 0; i < N; i++) free(A[i]);
        free(A); free(x); free(y);
    }

    qsort(tempos_linha, repeticoes, sizeof(double), compara_double);
    qsort(tempos_coluna, repeticoes, sizeof(double), compara_double);

    double mediana_linha = repeticoes % 2 == 0 ?
        (tempos_linha[repeticoes / 2 - 1] + tempos_linha[repeticoes / 2]) / 2.0 :
        tempos_linha[repeticoes / 2];

    double mediana_coluna = repeticoes % 2 == 0 ?
        (tempos_coluna[repeticoes / 2 - 1] + tempos_coluna[repeticoes / 2]) / 2.0 :
        tempos_coluna[repeticoes / 2];

    printf("%d\t%.6f\t%.6f\n", N, mediana_linha, mediana_coluna);

    free(tempos_linha);
    free(tempos_coluna);
}

int main() {
    int tamanhos[] = {2, 4, 8, 32, 64, 128, 256, 512};
    int n_testes = sizeof(tamanhos)/sizeof(tamanhos[0]);
    int repeticoes = 512; // Use número ímpar para facilitar mediana

    printf("Tamanho\tLinha(s)\tColuna(s)\n");

    for (int t = 0; t < n_testes; t++) {
        executa_teste_com_mediana(tamanhos[t], repeticoes);
    }

    return 0;
}
