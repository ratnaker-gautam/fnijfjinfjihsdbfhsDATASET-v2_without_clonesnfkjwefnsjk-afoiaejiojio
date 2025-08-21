//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 80
#define DELAY 100000

void draw_stars(int row, int col, int count) {
    printf("\033[H");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (i == row && j == col) {
                printf("\033[2J");
                printf("*");
            } else {
                printf("\033[2J");
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_ship(int *row, int *col, int direction) {
    switch (direction) {
        case 0:
            (*row)--;
            break;
        case 1:
            (*col)++;
            break;
        case 2:
            (*row)++;
            break;
        case 3:
            (*col)--;
            break;
    }
    if (*row < 0) {
        *row = ROWS - 1;
    } else if (*row >= ROWS) {
        *row = 0;
    }
    if (*col < 0) {
        *col = 0;
    } else if (*col >= COLS) {
        *col = 0;
    }
}

int main() {
    srand(time(NULL));
    int row = rand() % ROWS;
    int col = rand() % COLS;
    int score = 0;
    int game_over = 0;

    while (!game_over) {
        system("clear");
        draw_stars(row, col, score);
        printf("\nScore: %d\n", score);

        int key;
        scanf("%d", &key);

        move_ship(&row, &col, key);

        if (row == 0 && col == 0) {
            score++;
        } else if (row == ROWS - 1 && col == COLS - 1) {
            game_over = 1;
        }
    }

    return 0;
}