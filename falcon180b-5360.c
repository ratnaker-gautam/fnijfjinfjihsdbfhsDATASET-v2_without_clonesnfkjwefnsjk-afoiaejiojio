//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define NUM_PLAYERS 4
#define MAP_SIZE 10
#define STEP_SIZE 1
#define MAX_STEPS 100

typedef struct {
    int x;
    int y;
    bool is_moving;
} Player;

void print_map(Player players[], int map[MAP_SIZE][MAP_SIZE]) {
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            if (map[i][j] == 0) {
                printf(" ");
            } else if (map[i][j] == 1) {
                printf("#");
            } else if (map[i][j] == 2) {
                printf("*");
            } else {
                printf("%d", map[i][j]);
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    Player players[NUM_PLAYERS];
    int map[MAP_SIZE][MAP_SIZE] = {{0}};
    int steps = 0;

    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].x = rand() % MAP_SIZE;
        players[i].y = rand() % MAP_SIZE;
        players[i].is_moving = false;
    }

    while (steps < MAX_STEPS) {
        print_map(players, map);

        for (int i = 0; i < NUM_PLAYERS; i++) {
            if (players[i].is_moving) {
                if (players[i].x < MAP_SIZE - 1 && map[players[i].x + 1][players[i].y] == 0) {
                    players[i].x++;
                } else if (players[i].x > 0 && map[players[i].x - 1][players[i].y] == 0) {
                    players[i].x--;
                } else if (players[i].y < MAP_SIZE - 1 && map[players[i].x][players[i].y + 1] == 0) {
                    players[i].y++;
                } else if (players[i].y > 0 && map[players[i].x][players[i].y - 1] == 0) {
                    players[i].y--;
                } else {
                    players[i].is_moving = false;
                }
            } else {
                int dx = rand() % 3 - 1;
                int dy = rand() % 3 - 1;
                if (dx == 0 && dy == 0) {
                    continue;
                }
                if (map[players[i].x + dx][players[i].y + dy] == 0) {
                    players[i].is_moving = true;
                    players[i].x += dx;
                    players[i].y += dy;
                }
            }
        }

        steps++;
    }

    return 0;
}