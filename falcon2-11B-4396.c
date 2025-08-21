//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int floor;
    int direction;
    int speed;
} Elevator;

Elevator create_elevator(int floor, int direction, int speed) {
    Elevator new_elevator;
    new_elevator.floor = floor;
    new_elevator.direction = direction;
    new_elevator.speed = speed;
    return new_elevator;
}

void move_elevator(Elevator *elevator, int direction) {
    elevator->direction = direction;
}

void stop_elevator(Elevator *elevator) {
    elevator->speed = 0;
}

int main() {
    Elevator e1 = create_elevator(1, 0, 1);
    move_elevator(&e1, 1);
    stop_elevator(&e1);

    Elevator e2 = create_elevator(2, 1, 1);
    move_elevator(&e2, 0);
    stop_elevator(&e2);

    Elevator e3 = create_elevator(3, 2, 1);
    move_elevator(&e3, 1);
    stop_elevator(&e3);

    Elevator e4 = create_elevator(4, 3, 1);
    move_elevator(&e4, 0);
    stop_elevator(&e4);

    Elevator e5 = create_elevator(5, 4, 1);
    move_elevator(&e5, 1);
    stop_elevator(&e5);

    Elevator e6 = create_elevator(6, 5, 1);
    move_elevator(&e6, 0);
    stop_elevator(&e6);

    Elevator e7 = create_elevator(7, 6, 1);
    move_elevator(&e7, 1);
    stop_elevator(&e7);

    Elevator e8 = create_elevator(8, 7, 1);
    move_elevator(&e8, 0);
    stop_elevator(&e8);

    Elevator e9 = create_elevator(9, 8, 1);
    move_elevator(&e9, 1);
    stop_elevator(&e9);

    Elevator e10 = create_elevator(10, 9, 1);
    move_elevator(&e10, 0);
    stop_elevator(&e10);

    Elevator e11 = create_elevator(11, 10, 1);
    move_elevator(&e11, 1);
    stop_elevator(&e11);

    Elevator e12 = create_elevator(12, 11, 1);
    move_elevator(&e12, 0);
    stop_elevator(&e12);

    Elevator e13 = create_elevator(13, 12, 1);
    move_elevator(&e13, 1);
    stop_elevator(&e13);

    Elevator e14 = create_elevator(14, 13, 1);
    move_elevator(&e14, 0);
    stop_elevator(&e14);

    Elevator e15 = create_elevator(15, 14, 1);
    move_elevator(&e15, 1);
    stop_elevator(&e15);

    Elevator e16 = create_elevator(16, 15, 1);
    move_elevator(&e16, 0);
    stop_elevator(&e16);

    Elevator e17 = create_elevator(17, 16, 1);
    move_elevator(&e17, 1);
    stop_elevator(&e17);

    Elevator e18 = create_elevator(18, 17, 1);
    move_elevator(&e18, 0);
    stop_elevator(&e18);

    Elevator e19 = create_elevator(19, 18, 1);
    move_elevator(&e19, 1);
    stop_elevator(&e19);

    Elevator e20 = create_elevator(20, 19, 1);
    move_elevator(&e20, 0);
    stop_elevator(&e20);

    return 0;
}