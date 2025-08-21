//Code Llama-13B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define ROWS 10
#define COLS 10

// Procedural Generation
void generate_map(char map[ROWS][COLS]) {
    srand(time(NULL));

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            map[i][j] = ' ';
        }
    }

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (rand() % 2 == 0) {
                map[i][j] = 'X';
            }
        }
    }
}

// Game Logic
void game_loop(char map[ROWS][COLS]) {
    while (1) {
        system("cls");
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                printf("%c", map[i][j]);
            }
            printf("\n");
        }

        char input = getchar();
        if (input == 'w') {
            move_up(map);
        } else if (input == 's') {
            move_down(map);
        } else if (input == 'a') {
            move_left(map);
        } else if (input == 'd') {
            move_right(map);
        } else if (input == 'q') {
            break;
        }
    }
}

void move_up(char map[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (map[i][j] == ' ') {
                map[i][j] = 'X';
            }
        }
    }
}

void move_down(char map[ROWS][COLS]) {
    for (int i = ROWS - 1; i >= 0; i--) {
        for (int j = 0; j < COLS; j++) {
            if (map[i][j] == ' ') {
                map[i][j] = 'X';
            }
        }
    }
}

void move_left(char map[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (map[i][j] == ' ') {
                map[i][j] = 'X';
            }
        }
    }
}

void move_right(char map[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = COLS - 1; j >= 0; j--) {
            if (map[i][j] == ' ') {
                map[i][j] = 'X';
            }
        }
    }
}

int main() {
    char map[ROWS][COLS];
    generate_map(map);
    game_loop(map);
    return 0;
}