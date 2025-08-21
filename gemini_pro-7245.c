//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WORLD_WIDTH 100
#define WORLD_HEIGHT 100
#define NUM_OBSTACLES 10
#define NUM_VEHICLES 2

struct Obstacle {
    int x, y;
};

struct Vehicle {
    int x, y;
    int speed;
    int direction; // 0: up, 1: right, 2: down, 3: left
};

char world[WORLD_WIDTH][WORLD_HEIGHT];
struct Obstacle obstacles[NUM_OBSTACLES];
struct Vehicle vehicles[NUM_VEHICLES];

void init_world() {
    for (int i = 0; i < WORLD_WIDTH; i++) {
        for (int j = 0; j < WORLD_HEIGHT; j++) {
            world[i][j] = ' ';
        }
    }
}

void place_obstacles() {
    for (int i = 0; i < NUM_OBSTACLES; i++) {
        obstacles[i].x = rand() % WORLD_WIDTH;
        obstacles[i].y = rand() % WORLD_HEIGHT;
        world[obstacles[i].x][obstacles[i].y] = '#';
    }
}

void place_vehicles() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].x = rand() % WORLD_WIDTH;
        vehicles[i].y = rand() % WORLD_HEIGHT;
        vehicles[i].speed = rand() % 5 + 1;
        vehicles[i].direction = rand() % 4;
    }
}

void move_vehicles() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        switch (vehicles[i].direction) {
            case 0: // up
                if (vehicles[i].y > 0 && world[vehicles[i].x][vehicles[i].y - 1] != '#') {
                    vehicles[i].y--;
                }
                break;
            case 1: // right
                if (vehicles[i].x < WORLD_WIDTH - 1 && world[vehicles[i].x + 1][vehicles[i].y] != '#') {
                    vehicles[i].x++;
                }
                break;
            case 2: // down
                if (vehicles[i].y < WORLD_HEIGHT - 1 && world[vehicles[i].x][vehicles[i].y + 1] != '#') {
                    vehicles[i].y++;
                }
                break;
            case 3: // left
                if (vehicles[i].x > 0 && world[vehicles[i].x - 1][vehicles[i].y] != '#') {
                    vehicles[i].x--;
                }
                break;
        }
    }
}

void draw_world() {
    for (int i = 0; i < WORLD_WIDTH; i++) {
        for (int j = 0; j < WORLD_HEIGHT; j++) {
            printf("%c", world[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    init_world();
    place_obstacles();
    place_vehicles();

    while (1) {
        move_vehicles();
        draw_world();
        sleep(1);
    }

    return 0;
}