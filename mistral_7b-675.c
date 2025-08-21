//MISTRAL-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>

#define FORWARD 1
#define REVERSE -1
#define LEFT 0
#define RIGHT 3

typedef struct {
    int x;
    int y;
    int direction;
} Vehicle;

typedef struct {
    int forward_received;
    int reverse_received;
    int left_received;
    int right_received;
} RemoteControl;

void vehicle_move(Vehicle* vehicle, RemoteControl remote);
void remote_update(RemoteControl* remote, int forward, int reverse, int left, int right);

int main() {
    Vehicle car;
    RemoteControl remote;

    car.x = 0;
    car.y = 0;
    car.direction = 0;

    remote.forward_received = 0;
    remote.reverse_received = 0;
    remote.left_received = 0;
    remote.right_received = 0;

    while (1) {
        vehicle_move(&car, remote);
        remote_update(&remote, 0, 0, 0, 0);
        printf("Car position: (%d, %d)\n", car.x, car.y);
        printf("Remote control status: forward=%d, reverse=%d, left=%d, right=%d\n",
            remote.forward_received, remote.reverse_received, remote.left_received, remote.right_received);
    }

    return 0;
}

void vehicle_move(Vehicle* vehicle, RemoteControl remote) {
    if (remote.forward_received) {
        vehicle->x += FORWARD;
    }

    if (remote.reverse_received) {
        vehicle->x -= FORWARD;
    }

    if (remote.left_received) {
        vehicle->direction = (vehicle->direction + LEFT) % 4;
    }

    if (remote.right_received) {
        vehicle->direction = (vehicle->direction + RIGHT) % 4;
    }
}

void remote_update(RemoteControl* remote, int forward, int reverse, int left, int right) {
    remote->forward_received = forward;
    remote->reverse_received = reverse;
    remote->left_received = left;
    remote->right_received = right;
}