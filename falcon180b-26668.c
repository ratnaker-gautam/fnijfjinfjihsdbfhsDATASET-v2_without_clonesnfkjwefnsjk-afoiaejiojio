//Falcon-180B DATASET v1.0 Category: Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

void print_map(int map[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (map[i][j] == 1) {
                printf("X ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

void generate_map(int map[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            map[i][j] = rand() % 2;
        }
    }
}

int main() {
    srand(time(NULL));

    int map[ROWS][COLS];
    generate_map(map);

    int player_x = 0;
    int player_y = 0;

    while (1) {
        system("clear");
        print_map(map);

        char move;
        scanf("%c", &move);

        switch (move) {
            case 'w':
                if (player_y > 0 && map[player_y - 1][player_x] == 0) {
                    player_y--;
                }
                break;
            case's':
                if (player_y < ROWS - 1 && map[player_y + 1][player_x] == 0) {
                    player_y++;
                }
                break;
            case 'a':
                if (player_x > 0 && map[player_y][player_x - 1] == 0) {
                    player_x--;
                }
                break;
            case 'd':
                if (player_x < COLS - 1 && map[player_y][player_x + 1] == 0) {
                    player_x++;
                }
                break;
            default:
                break;
        }

        if (map[player_y][player_x] == 1) {
            printf("You hit a wall!\n");
        }
    }

    return 0;
}