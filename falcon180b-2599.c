//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 60

void draw_map(char map[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; ++i) {
        for (j = 0; j < COLS; ++j) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void generate_map(char map[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; ++i) {
        for (j = 0; j < COLS; ++j) {
            map[i][j] = rand() % 2? '.' : '#';
        }
    }
}

int main() {
    srand(time(NULL));

    char map[ROWS][COLS];
    generate_map(map);

    int player_x = 0;
    int player_y = 0;

    while (1) {
        system("clear");
        draw_map(map);

        char key;
        scanf("%c", &key);

        switch (key) {
            case 'w':
                if (player_y > 0 && map[player_y - 1][player_x] == '.') {
                    player_y--;
                }
                break;
            case's':
                if (player_y < ROWS - 1 && map[player_y + 1][player_x] == '.') {
                    player_y++;
                }
                break;
            case 'a':
                if (player_x > 0 && map[player_y][player_x - 1] == '.') {
                    player_x--;
                }
                break;
            case 'd':
                if (player_x < COLS - 1 && map[player_y][player_x + 1] == '.') {
                    player_x++;
                }
                break;
            default:
                break;
        }

        map[player_y][player_x] = '@';

        int win = 1;
        for (int i = 0; i < ROWS; ++i) {
            for (int j = 0; j < COLS; ++j) {
                if (map[i][j] == '.') {
                    win = 0;
                    break;
                }
            }
            if (!win) {
                break;
            }
        }

        if (win) {
            printf("You won!\n");
            break;
        }
    }

    return 0;
}