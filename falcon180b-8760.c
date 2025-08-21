//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

#define MAX_CITIES 100
#define MAX_DISTANCE INT_MAX

typedef struct {
    char name[20];
    int x, y;
} City;

void swap(City *a, City *b) {
    City temp = *a;
    *a = *b;
    *b = temp;
}

int distance(City a, City b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void print_path(City path[], int n) {
    printf("Path: ");
    for (int i = 0; i < n; i++) {
        printf("%s ", path[i].name);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int n = rand() % (MAX_CITIES - 2) + 2;
    City cities[n];
    for (int i = 0; i < n; i++) {
        cities[i].x = rand() % 100;
        cities[i].y = rand() % 100;
        sprintf(cities[i].name, "City %d", i + 1);
    }
    int mst_dist = 0;
    int **parents = malloc(sizeof(int *) * n);
    for (int i = 0; i < n; i++) {
        parents[i] = malloc(sizeof(int) * n);
        for (int j = 0; j < n; j++) {
            parents[i][j] = -1;
        }
    }
    City path[n];
    path[0] = cities[0];
    for (int i = 1; i < n; i++) {
        int u = rand() % n;
        while (parents[u][i]!= -1) {
            u = rand() % n;
        }
        int v = rand() % n;
        while (parents[v][i]!= -1) {
            v = rand() % n;
        }
        if (distance(cities[u], cities[v]) < MAX_DISTANCE) {
            path[i] = cities[v];
            parents[u][i] = v;
            parents[v][i] = u;
            mst_dist += distance(cities[u], cities[v]);
        } else {
            path[i] = cities[u];
        }
    }
    printf("Minimum spanning tree distance: %d\n", mst_dist);
    print_path(path, n);
    return 0;
}