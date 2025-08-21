//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: Ken Thompson
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define ROWS 10
#define COLS 20

char map[ROWS][COLS];

void init_map() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            map[i][j] = '.';
        }
    }
}

void print_map() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    init_map();
    srand(time(NULL));
    int player_row = rand() % ROWS;
    int player_col = rand() % COLS;
    map[player_row][player_col] = '@';

    while (1) {
        print_map();
        printf("Press WASD keys to move.\n");
        char key = getchar();
        switch (key) {
            case 'w':
                if (player_row > 0 && map[player_row - 1][player_col] == '.') {
                    player_row--;
                    map[player_row][player_col] = '@';
                    map[player_row - 1][player_col] = '.';
                }
                break;
            case's':
                if (player_row < ROWS - 1 && map[player_row + 1][player_col] == '.') {
                    player_row++;
                    map[player_row][player_col] = '@';
                    map[player_row + 1][player_col] = '.';
                }
                break;
            case 'a':
                if (player_col > 0 && map[player_row][player_col - 1] == '.') {
                    player_col--;
                    map[player_row][player_col] = '@';
                    map[player_row][player_col - 1] = '.';
                }
                break;
            case 'd':
                if (player_col < COLS - 1 && map[player_row][player_col + 1] == '.') {
                    player_col++;
                    map[player_row][player_col] = '@';
                    map[player_row][player_col + 1] = '.';
                }
                break;
            default:
                break;
        }
    }

    return 0;
}