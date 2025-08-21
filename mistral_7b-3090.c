//MISTRAL-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Dennis Ritchie
#define PI 3.14159265358979323846
#define MIN_SPEED 10
#define MAX_SPEED 50
#define MIN_ANGLE -90
#define MAX_ANGLE 90

typedef struct {
    double x, y, angle;
    int speed;
} vehicle;

void move_forward(vehicle *vehicle, double time_step) {
    vehicle->speed += 5;
    if (vehicle->speed > MAX_SPEED) {
        vehicle->speed = MAX_SPEED;
    }
    vehicle->x += vehicle->speed * cos(vehicle->angle * PI / 180) * time_step;
    vehicle->y += vehicle->speed * sin(vehicle->angle * PI / 180) * time_step;
}

void move_backward(vehicle *vehicle, double time_step) {
    vehicle->speed -= 5;
    if (vehicle->speed < MIN_SPEED) {
        vehicle->speed = MIN_SPEED;
    }
    vehicle->x -= vehicle->speed * cos(vehicle->angle * PI / 180) * time_step;
    vehicle->y -= vehicle->speed * sin(vehicle->angle * PI / 180) * time_step;
}

void turn_left(vehicle *vehicle, double time_step) {
    vehicle->angle -= 5;
    if (vehicle->angle < MIN_ANGLE) {
        vehicle->angle = MIN_ANGLE;
    }
}

void turn_right(vehicle *vehicle, double time_step) {
    vehicle->angle += 5;
    if (vehicle->angle > MAX_ANGLE) {
        vehicle->angle = MAX_ANGLE;
    }
}

int main() {
    vehicle my_vehicle = {0, 0, 0, MIN_SPEED};
    double time_step = 0.1;

    while (1) {
        move_forward(&my_vehicle, time_step);
        printf("x: %.2f, y: %.2f, angle: %.2f, speed: %.2f\n", my_vehicle.x, my_vehicle.y, my_vehicle.angle, my_vehicle.speed);

        if (getchar() == 'w') {
            move_forward(&my_vehicle, time_step);
        } else if (getchar() == 's') {
            move_backward(&my_vehicle, time_step);
        } else if (getchar() == 'a') {
            turn_left(&my_vehicle, time_step);
        } else if (getchar() == 'd') {
            turn_right(&my_vehicle, time_step);
        }
    }

    return 0;
}