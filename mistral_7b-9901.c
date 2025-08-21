//MISTRAL-7B DATASET v1.0 Category: Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 15
#define BOMB_COUNT 10

typedef struct { int x, y; } pos_t;

int grid[HEIGHT][WIDTH];
int bombPositions[BOMB_COUNT];
int flaggedBombs = 0;

void print_grid(void);
void place_bombs(void);
void check_win(void);
void reveal_cell(int x, int y);
int check_adjacent(int x, int y);

int main() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; ++i)
        for (int j = 0; j < WIDTH; ++j)
            grid[i][j] = 0;

    place_bombs();

    int x, y;
    while (1) {
        print_grid();
        printf("Enter x, y: ");
        scanf("%d%d", &x, &y);

        if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
            printf("Invalid coordinates! Try again.\n");
            continue;
        }

        reveal_cell(x, y);
        check_win();
    }

    return 0;
}

void print_grid() {
    printf("\n");
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (grid[i][j] == -1)
                printf("B%c ", j + 'A');
            else if (grid[i][j] > 0)
                printf("%d%c ", grid[i][j], j + 'A');
            else
                printf("%c%c ", (i % 2 == 0) ? ' ' : '.', j + 'A');
        }
        printf("\n");
    }
}

void place_bombs() {
    for (int i = 0; i < BOMB_COUNT; ++i) {
        int posX, posY;
        do {
            posX = rand() % WIDTH;
            posY = rand() % HEIGHT;
        } while (grid[posY][posX] != 0);

        bombPositions[i] = posX + posY * WIDTH;
        grid[posY][posX] = -1;
    }
}

void reveal_cell(int x, int y) {
    int cellValue = grid[y][x];
    if (cellValue < 0) {
        printf("Boom!\n");
        flaggedBombs++;
        return;
    }

    if (cellValue == 0) {
        grid[y][x] = -1;
        for (int i = y - 1; i <= y + 1; ++i)
            for (int j = x - 1; j <= x + 1; ++j)
                if (i >= 0 && i < HEIGHT && j >= 0 && j < WIDTH && grid[i][j] >= 0)
                    reveal_cell(j, i);
    } else {
        printf("%d%c ", cellValue + 1, x + 'A');
    }
}

void check_win() {
    if (flaggedBombs == BOMB_COUNT) {
        printf("\nYou've won! Congratulations!\n");
        exit(0);
    }
}