//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20
#define SPEED 1
#define DELAY 100

// Define the car struct
typedef struct {
    int x, y;
    int direction;
} Car;

// Function prototypes
void init_car(Car* car);
void move_car(Car* car);
void turn_car(Car* car, int direction);
void draw_car(Car* car);

int main() {
    Car car;
    init_car(&car);

    while (1) {
        move_car(&car);
        turn_car(&car, 1);
        draw_car(&car);
        usleep(DELAY * 1000);
    }

    return 0;
}

// Initialize the car struct
void init_car(Car* car) {
    car->x = 0;
    car->y = 0;
    car->direction = 1;
}

// Move the car forward
void move_car(Car* car) {
    car->x += car->direction;
}

// Turn the car left or right
void turn_car(Car* car, int direction) {
    car->direction = direction;
}

// Draw the car on the screen
void draw_car(Car* car) {
    printf("Car: ");
    for (int i = 0; i < car->x; i++) {
        printf("-");
    }
    printf("\n");
}