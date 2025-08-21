//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

#define MAX_NODES 100
#define MAX_EDGES 1000

typedef struct {
    int n;
    int m;
    double complex **A;
    double complex *b;
    double complex *x;
} Circuit;

Circuit *createCircuit(int n, int m) {
    Circuit *C = malloc(sizeof(Circuit));
    C->n = n;
    C->m = m;
    C->A = malloc(n * sizeof(double complex *));
    for (int i = 0; i < n; i++) {
        C->A[i] = malloc(m * sizeof(double complex));
    }
    C->b = malloc(n * sizeof(double complex));
    C->x = malloc(m * sizeof(double complex));
    return C;
}

void destroyCircuit(Circuit *C) {
    for (int i = 0; i < C->n; i++) {
        free(C->A[i]);
    }
    free(C->A);
    free(C->b);
    free(C->x);
    free(C);
}

void addEdge(Circuit *C, int i, int j, double complex w) {
    C->A[i][j] = w;
}

void addNode(Circuit *C, double complex v) {
    C->b[C->n] = v;
    C->n++;
}

void solveCircuit(Circuit *C) {
    for (int i = 0; i < C->n; i++) {
        for (int j = 0; j < C->m; j++) {
            C->x[j] += C->A[i][j] * C->b[i];
        }
    }
}

int main() {
    Circuit *C = createCircuit(3, 2);
    addEdge(C, 0, 0, 1.0 + 0.0i);
    addEdge(C, 0, 1, -1.0 + 0.0i);
    addEdge(C, 1, 0, -1.0 + 0.0i);
    addEdge(C, 1, 1, 2.0 + 0.0i);
    addNode(C, 1.0 + 0.0i);
    addNode(C, 2.0 + 0.0i);
    solveCircuit(C);
    for (int i = 0; i < C->m; i++) {
        printf("x[%d] = %f + %fi\n", i, creal(C->x[i]), cimag(C->x[i]));
    }
    destroyCircuit(C);
    return 0;
}