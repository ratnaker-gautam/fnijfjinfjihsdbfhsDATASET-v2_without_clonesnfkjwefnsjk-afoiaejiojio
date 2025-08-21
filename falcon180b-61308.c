//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define NUM_ROWS 20
#define NUM_COLS 80

void generate_map(char map[NUM_ROWS][NUM_COLS]);
void print_map(const char map[NUM_ROWS][NUM_COLS]);
void play_game(char map[NUM_ROWS][NUM_COLS]);

int main() {
    srand(time(NULL));

    char map[NUM_ROWS][NUM_COLS];
    generate_map(map);
    print_map(map);

    play_game(map);

    return 0;
}

void generate_map(char map[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; ++i) {
        for (int j = 0; j < NUM_COLS; ++j) {
            map[i][j] = rand() % 2? '.' : '#';
        }
    }
}

void print_map(const char map[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; ++i) {
        for (int j = 0; j < NUM_COLS; ++j) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void play_game(char map[NUM_ROWS][NUM_COLS]) {
    int player_x = 0;
    int player_y = 0;

    while (true) {
        system("clear");
        print_map(map);

        char key = getchar();

        switch (key) {
            case 'w':
                if (player_y > 0 && map[player_y - 1][player_x] == '.') {
                    player_y--;
                }
                break;
            case's':
                if (player_y < NUM_ROWS - 1 && map[player_y + 1][player_x] == '.') {
                    player_y++;
                }
                break;
            case 'a':
                if (player_x > 0 && map[player_y][player_x - 1] == '.') {
                    player_x--;
                }
                break;
            case 'd':
                if (player_x < NUM_COLS - 1 && map[player_y][player_x + 1] == '.') {
                    player_x++;
                }
                break;
            default:
                break;
        }

        if (map[player_y][player_x] == '#') {
            printf("You hit a wall!\n");
        }
    }
}