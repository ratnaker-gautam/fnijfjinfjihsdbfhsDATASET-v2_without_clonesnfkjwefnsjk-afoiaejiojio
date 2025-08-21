//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: imaginative
#include <stdio.h>

typedef struct {
    int id;
    int position;
    int speed;
    char direction;
} Car;

void update_position(Car* cars, int num_cars, int time);
void update_speed(Car* cars, int num_cars);
void check_end_of_lane(Car* cars, int* lane_counter);
void check_moving_forward(Car* cars, int* lane_counter);
void check_moving_backward(Car* cars, int* lane_counter);
void check_start_of_lane(Car* cars, int* lane_counter);

int main() {
    Car cars[10];
    int time = 0;
    int i;

    for (i = 0; i < 10; i++) {
        cars[i].id = i + 1;
        cars[i].position = 0;
        cars[i].speed = 0;
        cars[i].direction = 'f'; // forward
    }

    int lane_counter = 1;

    while (time < 10) {
        update_position(cars, 10, time);
        update_speed(cars, 10);
        check_end_of_lane(&cars[0], &lane_counter);
        check_moving_forward(&cars[0], &lane_counter);
        check_moving_backward(&cars[0], &lane_counter);
        check_start_of_lane(&cars[0], &lane_counter);

        printf("time: %d\n", time);
        printf("cars:\n");
        for (i = 0; i < 10; i++) {
            printf("car %d: position: %d, speed: %d, direction: %c\n", cars[i].id, cars[i].position, cars[i].speed, cars[i].direction);
        }
        time++;
    }

    return 0;
}

void update_position(Car* cars, int num_cars, int time) {
    int i;
    for (i = 0; i < num_cars; i++) {
        if (cars[i].direction == 'f') {
            cars[i].position++;
        } else if (cars[i].direction == 'b') {
            cars[i].position--;
        }
    }
}

void update_speed(Car* cars, int num_cars) {
    int i;
    for (i = 0; i < num_cars; i++) {
        if (cars[i].direction == 'f') {
            cars[i].speed++;
        } else if (cars[i].direction == 'b') {
            cars[i].speed--;
        }
    }
}

void check_end_of_lane(Car* cars, int* lane_counter) {
    int i;
    for (i = 0; i < 10; i++) {
        if (cars[i].position == 0) {
            cars[i].speed = 0;
            (*lane_counter)++;
        }
    }
}

void check_moving_forward(Car* cars, int* lane_counter) {
    int i;
    for (i = 0; i < 10; i++) {
        if (cars[i].position > 0) {
            cars[i].speed = 0;
            (*lane_counter)--;
        }
    }
}

void check_moving_backward(Car* cars, int* lane_counter) {
    int i;
    for (i = 0; i < 10; i++) {
        if (cars[i].position < 10) {
            cars[i].speed = cars[i].speed;
            (*lane_counter)--;
        }
    }
}

void check_start_of_lane(Car* cars, int* lane_counter) {
    int i;
    for (i = 0; i < 10; i++) {
        if (cars[i].position == 10) {
            cars[i].direction = 'f';
            (*lane_counter)++;
        }
    }
}