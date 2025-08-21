//GEMINI-pro DATASET v1.0 Category: Game ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define NUM_BOMBS 10

char grid[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];
int bombs[HEIGHT][WIDTH];

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(int x, int y) {
    return x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH && !visited[x][y];
}

int count_bombs(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = x + i;
            int ny = y + j;
            if (is_valid_move(nx, ny) && bombs[nx][ny]) {
                count++;
            }
        }
    }
    return count;
}

void uncover_cell(int x, int y) {
    if (!is_valid_move(x, y)) {
        return;
    }

    visited[x][y] = 1;

    int num_bombs = count_bombs(x, y);
    grid[x][y] = num_bombs ? num_bombs + '0' : ' ';

    if (num_bombs == 0) {
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                int nx = x + i;
                int ny = y + j;
                uncover_cell(nx, ny);
            }
        }
    }
}

void plant_bombs() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BOMBS; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        while (bombs[x][y]) {
            x = rand() % HEIGHT;
            y = rand() % WIDTH;
        }
        bombs[x][y] = 1;
    }
}

int main() {
    plant_bombs();

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = '*';
        }
    }

    print_grid();

    int x, y;
    while (1) {
        printf("Enter x, y: ");
        scanf("%d %d", &x, &y);

        uncover_cell(x, y);

        print_grid();

        if (grid[x][y] == '*') {
            printf("Game over!\n");
            break;
        }

        int num_unvisited = 0;
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (!visited[i][j]) {
                    num_unvisited++;
                }
            }
        }

        if (num_unvisited == NUM_BOMBS) {
            printf("You win!\n");
            break;
        }
    }

    return 0;
}