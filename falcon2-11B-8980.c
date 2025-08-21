//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000
#define M 100

int main(int argc, char **argv) {
    srand(time(NULL));

    int board[N][N];
    int visited[N][N];
    int num_open_sites[N][N];

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            board[i][j] = 0;
            visited[i][j] = 0;
            num_open_sites[i][j] = 0;
        }
    }

    // Initialize the board with open sites
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            board[i][j] = 1;
            visited[i][j] = 0;
            num_open_sites[i][j] = 0;
        }
    }

    // Perform a random walk
    for (int i = 0; i < M; i++) {
        // Choose a random site
        int x = rand() % N;
        int y = rand() % N;

        // Check if the site is open
        if (board[x][y] == 1 && visited[x][y] == 0) {
            visited[x][y] = 1;
            num_open_sites[x][y] += 1;

            // Perform a random walk from the site
            int dx = rand() % 4 - 2;
            int dy = rand() % 4 - 2;
            for (int t = 0; t < 10; t++) {
                int nx = x + dx;
                int ny = y + dy;
                if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                    if (board[nx][ny] == 1 && visited[nx][ny] == 0) {
                        visited[nx][ny] = 1;
                        num_open_sites[nx][ny] += 1;
                    }
                }
                dx = rand() % 4 - 2;
                dy = rand() % 4 - 2;
            }
        }
    }

    // Print the final state of the board
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}