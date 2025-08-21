//MISTRAL-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 10
#define NUM_VEHICLES 50
#define PEASANT_SPEED 1
#define KNIGHT_SPEED 3

typedef struct {
    int x, y;
    int type; // 0 for peasant, 1 for knight
} Vehicle;

void draw_map(Vehicle vehicles[]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", i == 0 ? '+' : i == HEIGHT - 1 ? '|' : j == 0 ? '-' : j == WIDTH - 1 ? '+' : ' ');
        }
        printf("\n");
    }

    for (int i = 0; i < NUM_VEHICLES; i++) {
        printf(" %c", vehicles[i].type == 0 ? 'P' : 'K');
        printf("(%d, %d)", vehicles[i].x, vehicles[i].y);
    }
}

void move_vehicles(Vehicle vehicles[]) {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        if (vehicles[i].type == 0) { // peasant
            if (vehicles[i].x > 0) {
                vehicles[i].x--;
            }
        } else { // knight
            int dx = 2 * (rand() % 2 == 0 ? 1 : -1);
            int dy = 2 * (rand() % 2 == 0 ? 1 : -1);
            vehicles[i].x += dx;
            vehicles[i].y += dy;
            if (vehicles[i].x < 0 || vehicles[i].x >= WIDTH || vehicles[i].y < 0 || vehicles[i].y >= HEIGHT) {
                vehicles[i].x -= dx;
                vehicles[i].y -= dy;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    Vehicle vehicles[NUM_VEHICLES];

    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].x = rand() % WIDTH;
        vehicles[i].y = rand() % HEIGHT;
        vehicles[i].type = rand() % 2;
    }

    printf("Medieval Traffic Flow Simulation:\n");

    while (1) {
        draw_map(vehicles);
        move_vehicles(vehicles);
        fflush(stdout);
        usleep(50000); // sleep for 50ms
    }

    return 0;
}