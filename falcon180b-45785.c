//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

typedef struct {
    double x, y;
} point_t;

typedef struct {
    point_t front_left, front_right, back_left, back_right;
} car_t;

void move_car(car_t *car, double speed, double angle) {
    double cos_angle = cos(angle);
    double sin_angle = sin(angle);

    car->front_left.x += speed * cos_angle;
    car->front_left.y += speed * sin_angle;

    car->front_right.x += speed * cos_angle;
    car->front_right.y += speed * sin_angle;

    car->back_left.x += speed * cos_angle;
    car->back_left.y += speed * sin_angle;

    car->back_right.x += speed * cos_angle;
    car->back_right.y += speed * sin_angle;
}

void draw_car(car_t *car) {
    printf("FRONT LEFT: (%f, %f)\n", car->front_left.x, car->front_left.y);
    printf("FRONT RIGHT: (%f, %f)\n", car->front_right.x, car->front_right.y);
    printf("BACK LEFT: (%f, %f)\n", car->back_left.x, car->back_left.y);
    printf("BACK RIGHT: (%f, %f)\n", car->back_right.x, car->back_right.y);
}

int main() {
    srand(time(NULL));

    car_t car;
    car.front_left.x = 0;
    car.front_left.y = 0;
    car.front_right.x = 10;
    car.front_right.y = 0;
    car.back_left.x = -10;
    car.back_left.y = 0;
    car.back_right.x = 0;
    car.back_right.y = 10;

    int choice;
    do {
        printf("What would you like to do?\n");
        printf("1. Move forward\n");
        printf("2. Turn left\n");
        printf("3. Turn right\n");
        printf("4. Print current position\n");
        printf("5. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter speed (0-100): ");
                int speed = rand() % 101;
                move_car(&car, speed / 100.0, 0);
                break;
            case 2:
                double angle = rand() % 360;
                move_car(&car, 0, angle);
                break;
            case 3:
                angle = rand() % 360;
                move_car(&car, 0, angle);
                break;
            case 4:
                draw_car(&car);
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice!= 5);

    return 0;
}