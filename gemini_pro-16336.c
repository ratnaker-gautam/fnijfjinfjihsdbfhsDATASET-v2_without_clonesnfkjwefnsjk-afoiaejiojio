//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: portable
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define N 20
#define M 10

char grid[N][M];
char *words[] = {
    "APPLE", "ORANGE", "BANANA", "CHERRY", "GRAPE",
    "STRAWBERRY", "BLUEBERRY", "RASPBERRY", "BLACKBERRY", "KIWI"
};

void init_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            grid[i][j] = '.';
        }
    }
}

void print_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

void generate_grid() {
    int i, j, k, w, x, y, len;
    char dir;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            if (grid[i][j] != '.') {
                continue;
            }

            // Pick a random word
            w = rand() % 10;

            // Pick a random direction
            dir = rand() % 4;

            // Get the length of the word
            len = strlen(words[w]);

            switch (dir) {
                case 0: // Horizontal
                    if (j + len > M) {
                        continue;
                    }

                    for (k = 0; k < len; k++) {
                        grid[i][j + k] = words[w][k];
                    }

                    break;

                case 1: // Vertical
                    if (i + len > N) {
                        continue;
                    }

                    for (k = 0; k < len; k++) {
                        grid[i + k][j] = words[w][k];
                    }

                    break;

                case 2: // Diagonal (top-left to bottom-right)
                    if (i + len > N || j + len > M) {
                        continue;
                    }

                    for (k = 0; k < len; k++) {
                        grid[i + k][j + k] = words[w][k];
                    }

                    break;

                case 3: // Diagonal (top-right to bottom-left)
                    if (i + len > N || j - len < 0) {
                        continue;
                    }

                    for (k = 0; k < len; k++) {
                        grid[i + k][j - k] = words[w][k];
                    }

                    break;
            }
        }
    }

    // Fill in the remaining empty cells with random characters
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            if (grid[i][j] == '.') {
                grid[i][j] = 'a' + rand() % 26;
            }
        }
    }
}

int main() {
    // Initialize the grid
    init_grid();

    // Generate the grid
    generate_grid();

    // Print the grid
    print_grid();

    return 0;
}