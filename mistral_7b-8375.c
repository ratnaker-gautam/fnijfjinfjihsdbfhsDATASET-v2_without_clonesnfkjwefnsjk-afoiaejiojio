//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#define N 10
#define M 10

bool site[N][M];
bool visited[N][M];
int open_sites;

void print_board() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%c ", site[i][j] ? 'O' : '.');
        }
        printf("\n");
    }
}

bool connect(int x, int y) {
    if (x < 0 || x >= N || y < 0 || y >= M) return false;
    if (visited[x][y] || !site[x][y]) return false;

    visited[x][y] = true;
    open_sites--;

    if (x > 0 && site[x - 1][y]) connect(x - 1, y);
    if (x < N - 1 && site[x + 1][y]) connect(x + 1, y);
    if (y > 0 && site[x][y - 1]) connect(x, y - 1);
    if (y < M - 1 && site[x][y + 1]) connect(x, y + 1);

    return true;
}

void generate_board() {
    int total_sites = N * M;
    int sites_to_open = total_sites / 2;
    srand(time(NULL));

    for (int i = 0; i < sites_to_open; i++) {
        int x, y;
        do {
            x = rand() % N;
            y = rand() % M;
        } while (site[x][y]);

        site[x][y] = true;
    }

    open_sites = sites_to_open;
}

int main() {
    bool percolation;
    int i, j;

    generate_board();
    print_board();

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            if (site[i][j]) {
                visited[i][j] = true;
                percolation = connect(i, j);
                break;
            }
        }

        if (percolation) break;
    }

    if (i == N) {
        printf("Percolation occurs!\n");
    } else {
        printf("Percolation does not occur.\n");
    }

    print_board();

    return 0;
}