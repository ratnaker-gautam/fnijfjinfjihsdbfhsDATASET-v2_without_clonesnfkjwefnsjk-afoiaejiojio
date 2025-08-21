//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct {
    int start;
    int end;
    int weight;
} Edge;

Edge edges[MAX_EDGES];
int nodes[MAX_NODES];
int nnodes, nedges;

void init() {
    srand(time(NULL));
    for (int i = 0; i < MAX_NODES; i++) {
        nodes[i] = rand() % MAX_NODES;
    }
    nnodes = rand() % (MAX_NODES - 2) + 2;
    for (int i = 0; i < nnodes - 1; i++) {
        int start = nodes[i];
        int end = nodes[i + 1];
        int weight = rand() % 100;
        edges[i] = (Edge) {.start = start,.end = end,.weight = weight};
    }
    nedges = nnodes - 1;
}

void print_solution(int solution[MAX_NODES]) {
    for (int i = 0; i < nnodes; i++) {
        printf("%d ", solution[i]);
    }
    printf("\n");
}

void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void selection_sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx!= i) {
            swap(&arr[i], &arr[min_idx]);
        }
    }
}

int main() {
    init();
    int solution[MAX_NODES];
    for (int i = 0; i < nnodes; i++) {
        solution[i] = nodes[i];
    }
    selection_sort(solution, nnodes);
    printf("Solution: ");
    print_solution(solution);
    return 0;
}