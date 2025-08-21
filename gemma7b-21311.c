//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: active
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 20

typedef struct Car {
    int x;
    int y;
    int dir;
    int speed;
} Car;

Car cars[MAX_CARS];

void moveCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        switch (cars[i].dir) {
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

        if (cars[i].x >= 10 || cars[i].x <= 0) {
            cars[i].dir = (cars[i].dir + 1) % 4;
        }

        if (cars[i].y >= 10 || cars[i].y <= 0) {
            cars[i].dir = (cars[i].dir + 1) % 4;
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].x = rand() % 11;
        cars[i].y = rand() % 11;
        cars[i].dir = rand() % 4;
        cars[i].speed = rand() % 5 + 1;
    }

    while (1) {
        moveCars();
        sleep(1);
    }

    return 0;
}