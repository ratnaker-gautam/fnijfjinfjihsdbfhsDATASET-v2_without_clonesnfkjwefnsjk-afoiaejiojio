//MISTRAL-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 100
#define MIN_SPEED 0

typedef struct {
    int x, y;
    int speed;
} vehicle_t;

void move_vehicle(vehicle_t *vehicle, int signal) {
    if (signal == 'F') {
        vehicle->speed += 5;
        if (vehicle->speed > MAX_SPEED)
            vehicle->speed = MAX_SPEED;
    } else if (signal == 'B') {
        vehicle->speed -= 5;
        if (vehicle->speed < MIN_SPEED)
            vehicle->speed = MIN_SPEED;
    } else if (signal == 'L') {
        vehicle->x--;
    } else if (signal == 'R') {
        vehicle->x++;
    } else if (signal == 'U') {
        vehicle->y++;
    } else if (signal == 'D') {
        vehicle->y--;
    }
}

int generate_signal() {
    int signals[] = {'F', 'B', 'L', 'R', 'U', 'D'};
    int random_index = rand() % 6;
    return signals[random_index];
}

int main() {
    srand(time(NULL));
    vehicle_t vehicle = {.x = 0, .y = 0, .speed = MIN_SPEED};

    while (1) {
        move_vehicle(&vehicle, generate_signal());
        printf("Position: (%d, %d) Speed: %d\n", vehicle.x, vehicle.y, vehicle.speed);
        sleep(1);
    }

    return 0;
}