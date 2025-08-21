//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_ROAD_LENGTH 100

typedef struct Car {
    int position;
    int speed;
    int direction;
    int lane;
} Car;

Car cars[MAX_CARS];

void initialize_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].position = rand() % MAX_ROAD_LENGTH;
        cars[i].speed = rand() % 5 + 1;
        cars[i].direction = rand() % 2;
        cars[i].lane = rand() % 3;
    }
}

void update_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        switch (cars[i].direction) {
            case 0:
                cars[i].position++;
                break;
            case 1:
                cars[i].position--;
                break;
        }

        if (cars[i].position >= MAX_ROAD_LENGTH) {
            cars[i].direction = 1;
            cars[i].position = MAX_ROAD_LENGTH - 1;
        }

        if (cars[i].position <= 0) {
            cars[i].direction = 0;
            cars[i].position = 0;
        }
    }
}

void draw_road() {
    for (int i = 0; i < MAX_ROAD_LENGTH; i++) {
        for (int j = 0; j < MAX_CARS; j++) {
            if (cars[j].position == i) {
                switch (cars[j].lane) {
                    case 0:
                        printf("O ");
                        break;
                    case 1:
                        printf("X ");
                        break;
                    case 2:
                        printf("R ");
                        break;
                }
            } else {
                printf("  ");
            }
        }

        printf("\n");
    }
}

int main() {
    initialize_cars();

    for (int i = 0; i < 10; i++) {
        update_cars();
        draw_road();
    }

    return 0;
}