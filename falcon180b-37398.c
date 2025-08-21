//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define NUM_CELLS (HEIGHT * WIDTH)

int board[HEIGHT][WIDTH];

void init_board() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            int nx = (x + i) % HEIGHT;
            int ny = (y + j) % WIDTH;
            if (nx >= 0 && ny >= 0 && nx < HEIGHT && ny < WIDTH) {
                count += board[nx][ny];
            }
        }
    }
    count -= board[x][y];
    return count;
}

void next_generation() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(i, j);
            if (neighbors == 3 || (neighbors == 2 && board[i][j] == 1)) {
                board[i][j] = 1;
            } else if (neighbors < 2 || (neighbors == 2 && board[i][j] == 0)) {
                board[i][j] = 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_board();
    int generation = 0;
    while (1) {
        system("clear");
        printf("Generation %d\n", generation);
        print_board();
        next_generation();
        generation++;
        sleep(1);
    }
    return 0;
}