//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define INF 9999

int dist[N][N];
int prev[N][N];

void init_dist() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (i == j)
                dist[i][j] = 0;
            else
                dist[i][j] = INF;
        }
    }
}

void init_prev() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            prev[i][j] = -1;
        }
    }
}

void read_input() {
    int i, j, k;
    FILE *fp;
    fp = fopen("input.txt", "r");
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            fscanf(fp, "%d", &dist[i][j]);
        }
    }
    fclose(fp);
}

void dijkstra(int start) {
    int u, v, min_dist, i;
    for (u = 0; u < N; u++) {
        dist[u][start] = 0;
        prev[u][start] = -2;
    }
    for (i = 1; i < N; i++) {
        for (u = 0; u < N; u++) {
            for (v = 0; v < N; v++) {
                if (dist[u][v] > dist[u][start] + dist[start][v]) {
                    dist[u][v] = dist[u][start] + dist[start][v];
                    prev[u][v] = start;
                }
            }
        }
    }
}

void print_solution() {
    int i, j;
    printf("Vertex\t Distance from Source\n");
    for (i = 0; i < N; i++) {
        printf("%d \t %d\n", i, dist[i][0]);
    }
}

int main() {
    int i, j;
    srand(time(0));
    init_dist();
    init_prev();
    read_input();
    dijkstra(0);
    print_solution();
    return 0;
}