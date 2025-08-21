//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define MAX_MOTORS 4

typedef struct {
    int id;
    int position;
    int speed;
    int direction;
} motor_t;

motor_t motors[MAX_MOTORS];

void init_motors() {
    for (int i = 0; i < MAX_MOTORS; i++) {
        motors[i].id = i;
        motors[i].position = 0;
        motors[i].speed = 0;
        motors[i].direction = 0;
    }
}

void move_motor(motor_t *motor, int speed, int direction) {
    motor->speed = speed;
    motor->direction = direction;
}

void update_motors() {
    for (int i = 0; i < MAX_MOTORS; i++) {
        motor_t *motor = &motors[i];
        motor->position += motor->speed * motor->direction;
    }
}

void print_motors() {
    for (int i = 0; i < MAX_MOTORS; i++) {
        motor_t *motor = &motors[i];
        printf("Motor %d: position %d, speed %d, direction %d\n", motor->id, motor->position, motor->speed, motor->direction);
    }
}

int main() {
    init_motors();

    move_motor(&motors[0], 10, 1);
    move_motor(&motors[1], 10, -1);
    move_motor(&motors[2], 20, 1);
    move_motor(&motors[3], 20, -1);

    update_motors();

    print_motors();

    return 0;
}