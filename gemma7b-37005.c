//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: careful
#include <stdlib.h>
#include <time.h>

#define MAX_Cars 10
#define MAX_Speed 5

typedef struct Car {
    int x, y;
    int speed;
    int direction;
} Car;

Car cars[MAX_Cars];

void initializeCars() {
    for (int i = 0; i < MAX_Cars; i++) {
        cars[i].x = rand() % 100;
        cars[i].y = rand() % 100;
        cars[i].speed = rand() % MAX_Speed + 1;
        cars[i].direction = rand() % 4;
    }
}

void moveCars() {
    for (int i = 0; i < MAX_Cars; i++) {
        switch (cars[i].direction) {
            case 0:
                cars[i].x++;
                break;
            case 1:
                cars[i].y++;
                break;
            case 2:
                cars[i].x--;
                break;
            case 3:
                cars[i].y--;
                break;
        }

        cars[i].x = (cars[i].x < 0) ? 0 : cars[i].x;
        cars[i].y = (cars[i].y < 0) ? 0 : cars[i].y;
    }
}

int main() {
    initializeCars();
    moveCars();

    return 0;
}