//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAP_SIZE 10
#define MOVE_SPEED 1
#define LOG_SIZE 50

char map[MAP_SIZE][MAP_SIZE];
int player_x, player_y;
bool game_over = false;

char log[LOG_SIZE];
int log_index = 0;

void init_map() {
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            map[i][j] = rand() % 2? '.' : '#';
        }
    }
    player_x = 0;
    player_y = 0;
}

void print_map() {
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            if (i == player_x && j == player_y) {
                printf("@");
            } else {
                printf("%c", map[i][j]);
            }
        }
        printf("\n");
    }
}

void move(int dx, int dy) {
    int new_x = player_x + dx;
    int new_y = player_y + dy;
    if (new_x >= 0 && new_x < MAP_SIZE && new_y >= 0 && new_y < MAP_SIZE && map[new_x][new_y]!= '#') {
        player_x = new_x;
        player_y = new_y;
    }
}

int main() {
    srand(time(NULL));
    init_map();

    while (!game_over) {
        print_map();
        int ch = getchar();
        if (ch == 'w' || ch == 'W') {
            move(0, -1);
        } else if (ch =='s' || ch == 'S') {
            move(0, 1);
        } else if (ch == 'a' || ch == 'A') {
            move(-1, 0);
        } else if (ch == 'd' || ch == 'D') {
            move(1, 0);
        }

        if (player_x == MAP_SIZE - 1 && player_y == MAP_SIZE - 1) {
            printf("Congratulations, you have reached the end of the maze!\n");
            game_over = true;
        } else if (player_x < 0 || player_x >= MAP_SIZE || player_y < 0 || player_y >= MAP_SIZE) {
            printf("You have fallen off the edge of the maze. Game over.\n");
            game_over = true;
        }
    }

    return 0;
}