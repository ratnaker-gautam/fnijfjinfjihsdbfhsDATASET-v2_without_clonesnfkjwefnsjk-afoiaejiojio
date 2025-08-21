//Code Llama-13B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: ultraprecise
// C Remote Control Vehicle Simulation Example Program

#include <stdio.h>
#include <stdlib.h>

// Define vehicle structure
struct vehicle {
    int x; // x coordinate
    int y; // y coordinate
    int speed; // speed
    int direction; // direction
};

// Define vehicle functions
void move_forward(struct vehicle *v) {
    v->x += v->speed;
}

void move_backward(struct vehicle *v) {
    v->x -= v->speed;
}

void turn_left(struct vehicle *v) {
    v->direction = (v->direction + 1) % 360;
}

void turn_right(struct vehicle *v) {
    v->direction = (v->direction - 1) % 360;
}

void accelerate(struct vehicle *v) {
    v->speed += 1;
}

void brake(struct vehicle *v) {
    v->speed -= 1;
}

// Main function
int main() {
    // Initialize vehicle
    struct vehicle v;
    v.x = 0;
    v.y = 0;
    v.speed = 0;
    v.direction = 0;

    // Control vehicle using keyboard input
    while (1) {
        int c = getchar();
        switch (c) {
            case 'w':
                move_forward(&v);
                break;
            case 's':
                move_backward(&v);
                break;
            case 'a':
                turn_left(&v);
                break;
            case 'd':
                turn_right(&v);
                break;
            case 'q':
                accelerate(&v);
                break;
            case 'e':
                brake(&v);
                break;
            case ' ':
                printf("Vehicle: (%d, %d) Speed: %d Direction: %d\n", v.x, v.y, v.speed, v.direction);
                break;
            default:
                break;
        }
    }

    return 0;
}