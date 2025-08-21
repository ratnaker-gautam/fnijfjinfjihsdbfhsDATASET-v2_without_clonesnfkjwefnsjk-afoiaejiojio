//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define MAX_COLOR 6

int adj_matrix[N][N] = {
    {0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
    {1, 0, 1, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 0, 1, 0, 0, 0, 0, 0, 0},
    {0, 0, 1, 0, 1, 0, 0, 0, 0, 0},
    {0, 0, 0, 1, 0, 1, 0, 0, 0, 0},
    {0, 0, 0, 0, 1, 0, 1, 0, 0, 0},
    {0, 0, 0, 0, 0, 1, 0, 1, 0, 0},
    {0, 0, 0, 0, 0, 0, 1, 0, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 1, 0, 1},
    {0, 0, 0, 0, 0, 0, 0, 0, 1, 0}
};

void print_solution(int solution[N]) {
    printf("Solution:\n");
    for (int i = 0; i < N; i++) {
        printf("%d: %d\n", i, solution[i]);
    }
}

int is_valid(int solution[N], int vertex, int color) {
    for (int i = 0; i < N; i++) {
        if (adj_matrix[vertex][i] == 1 && solution[i] == color) {
            return 0;
        }
    }
    return 1;
}

void backtrack(int solution[N], int vertex, int color) {
    if (vertex == N) {
        print_solution(solution);
        return;
    }
    for (int i = 1; i <= MAX_COLOR; i++) {
        if (is_valid(solution, vertex, i)) {
            solution[vertex] = i;
            backtrack(solution, vertex + 1, i);
        }
    }
}

int main() {
    srand(time(0));
    int solution[N];
    for (int i = 0; i < N; i++) {
        solution[i] = rand() % MAX_COLOR + 1;
    }
    backtrack(solution, 0, 1);
    return 0;
}