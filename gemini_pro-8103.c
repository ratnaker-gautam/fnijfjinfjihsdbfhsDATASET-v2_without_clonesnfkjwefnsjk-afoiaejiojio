//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y;
    int speed;
    int direction;
} Car;

int main() {
    srand(time(NULL));

    int num_cars = 100;
    Car cars[num_cars];

    for (int i = 0; i < num_cars; i++) {
        cars[i].x = rand() % 100;
        cars[i].y = rand() % 100;
        cars[i].speed = rand() % 10;
        cars[i].direction = rand() % 4;
    }

    int iterations = 1000;

    for (int i = 0; i < iterations; i++) {
        for (int j = 0; j < num_cars; j++) {
            Car car = cars[j];

            int new_x = car.x;
            int new_y = car.y;

            switch (car.direction) {
                case 0:
                    new_x += car.speed;
                    break;
                case 1:
                    new_y += car.speed;
                    break;
                case 2:
                    new_x -= car.speed;
                    break;
                case 3:
                    new_y -= car.speed;
                    break;
            }

            if (new_x < 0 || new_x > 100) {
                car.direction = rand() % 2;
            }

            if (new_y < 0 || new_y > 100) {
                car.direction = (car.direction + 2) % 4;
            }

            car.x = new_x;
            car.y = new_y;

            cars[j] = car;
        }
    }

    return 0;
}