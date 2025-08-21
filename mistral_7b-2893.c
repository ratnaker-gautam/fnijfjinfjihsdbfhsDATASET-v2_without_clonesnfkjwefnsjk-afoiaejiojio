//MISTRAL-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 10
#define LENGTH 10
#define NUM_CARS 50

typedef struct {
    int x, y;
    int speed;
    int direction;
} Car;

int road[WIDTH][LENGTH];
Car cars[NUM_CARS];

void init_road() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < LENGTH; j++) {
            road[i][j] = 0;
        }
    }
}

void init_cars() {
    srand(time(NULL));

    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].x = rand() % WIDTH;
        cars[i].y = rand() % LENGTH;
        cars[i].speed = rand() % 3 + 1;
        cars[i].direction = rand() % 4;
    }
}

void print_road() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < LENGTH; j++) {
            printf("%d ", road[i][j]);
        }
        printf("\n");
    }
}

void move_car(Car* car) {
    int new_x = car->x + car->speed * sin(M_PI * car->direction / 2);
    int new_y = car->y + car->speed * cos(M_PI * car->direction / 2);

    if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < LENGTH) {
        car->x = new_x;
        car->y = new_y;
    } else {
        car->speed *= -1;
    }
}

void collide_cars(Car* car1, Car* car2) {
    int dx = car1->x - car2->x;
    int dy = car1->y - car2->y;

    if (sqrt(dx * dx + dy * dy) < car1->speed / 2 + car2->speed / 2) {
        car1->speed *= -1;
        car2->speed *= -1;
    }
}

void simulate_step() {
    for (int i = 0; i < NUM_CARS; i++) {
        move_car(&cars[i]);
        for (int j = i + 1; j < NUM_CARS; j++) {
            if (abs(cars[i].x - cars[j].x) + abs(cars[i].y - cars[j].y) <= 1) {
                collide_cars(&cars[i], &cars[j]);
            }
        }
        road[cars[i].x][cars[i].y] = 1;
    }
}

int main() {
    init_road();
    init_cars();

    for (int i = 0; i < 100; i++) {
        simulate_step();
        system("clear");
        print_road();
        sleep(0.01);
    }

    return 0;
}