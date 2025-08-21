//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>

#define KEY_UP 'w'
#define KEY_DOWN 's'
#define KEY_LEFT 'a'
#define KEY_RIGHT 'd'
#define KEY_QUIT 'q'

typedef struct {
    int x;
    int y;
} position;

typedef struct {
    position pos;
    int speed;
    int direction;
} vehicle;

void init_vehicle(vehicle *v) {
    v->pos.x = 0;
    v->pos.y = 0;
    v->speed = 0;
    v->direction = 0;
}

void move_vehicle(vehicle *v, char key) {
    switch (key) {
        case KEY_UP:
            v->pos.y -= v->speed;
            break;
        case KEY_DOWN:
            v->pos.y += v->speed;
            break;
        case KEY_LEFT:
            v->pos.x -= v->speed;
            break;
        case KEY_RIGHT:
            v->pos.x += v->speed;
            break;
    }
}

void display_vehicle(vehicle *v) {
    printf("Vehicle position: (%d, %d)\n", v->pos.x, v->pos.y);
}

int main() {
    // Initialize vehicle
    vehicle v;
    init_vehicle(&v);

    // Set terminal to raw mode
    struct termios oldt, newt;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);

    // Main loop
    while (1) {
        // Get key press
        char key = getchar();

        // Move vehicle
        move_vehicle(&v, key);

        // Display vehicle
        display_vehicle(&v);

        // Quit if key is 'q'
        if (key == KEY_QUIT) {
            break;
        }
    }

    // Reset terminal to original mode
    tcsetattr(0, TCSANOW, &oldt);

    return 0;
}