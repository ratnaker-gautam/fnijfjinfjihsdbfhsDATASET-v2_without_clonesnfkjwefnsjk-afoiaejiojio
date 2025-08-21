//MISTRAL-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define CAR_WIDTH 3
#define CAR_HEIGHT 2

typedef struct {
    int x;
    int y;
} position;

typedef struct {
    int is_on;
    int x;
    int y;
    position car_position;
} rc_car;

void initialize_car(rc_car *car) {
    car->is_on = 1;
    car->x = WIDTH / 2;
    car->y = HEIGHT / 2;
    car->car_position.x = car->x;
    car->car_position.y = car->y;
}

void move_car_left(rc_car *car) {
    car->car_position.x--;
}

void move_car_right(rc_car *car) {
    car->car_position.x++;
}

void move_car_up(rc_car *car) {
    if (car->car_position.y > 0) {
        car->car_position.y--;
    }
}

void move_car_down(rc_car *car) {
    if (car->car_position.y < HEIGHT - 1) {
        car->car_position.y++;
    }
}

void display_car_position(rc_car car) {
    printf("\033[%d;%dH%c", car.car_position.y + 1, car.car_position.x + 1, 'C');
}

void simulate_rc_car(rc_car *car) {
    int remote_input;

    initialize_car(car);

    while (car->is_on) {
        printf("\033[2J"); // Clear the screen

        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (i == car->car_position.y && j == car->car_position.x) {
                    printf("C");
                } else {
                    printf(".");
                }
            }
            printf("\n");
        }

        display_car_position(*car);

        printf("Enter remote control input (0-5): ");
        scanf("%d", &remote_input);

        switch (remote_input) {
            case 1:
                move_car_left(car);
                break;
            case 2:
                move_car_right(car);
                break;
            case 3:
                move_car_up(car);
                break;
            case 4:
                move_car_down(car);
                break;
            case 5:
                car->is_on = 0;
                printf("Car turned off.\n");
                break;
            default:
                printf("Invalid remote control input.\n");
        }

        sleep(0.1); // Simulate a delay between movements
    }
}

int main() {
    rc_car my_rc_car;

    srand(time(NULL));

    printf("Welcome to the RC Car Simulator!\n");
    printf("Press ENTER to start the car.\n");
    getchar();

    simulate_rc_car(&my_rc_car);

    printf("Car turned off.\n");

    return 0;
}