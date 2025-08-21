//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Remote control commands
enum commands {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    STOP
};

// Vehicle state
struct vehicle {
    int16_t x;
    int16_t y;
    int8_t angle;
};

// Command buffer
#define BUFFER_SIZE 10
enum commands command_buffer[BUFFER_SIZE];
uint8_t buffer_head = 0;
uint8_t buffer_tail = 0;

// Vehicle initialization
struct vehicle init_vehicle(void) {
    struct vehicle v;
    v.x = 0;
    v.y = 0;
    v.angle = 0;
    return v;
}

// Remote control input
void remote_control(struct vehicle *v) {
    // Read command from buffer
    enum commands command = command_buffer[buffer_head];
    buffer_head = (buffer_head + 1) % BUFFER_SIZE;

    // Execute command
    switch (command) {
        case FORWARD:
            v->y += 1;
            break;
        case BACKWARD:
            v->y -= 1;
            break;
        case LEFT:
            v->angle -= 1;
            break;
        case RIGHT:
            v->angle += 1;
            break;
        case STOP:
            break;
    }
}

// Vehicle movement
void move_vehicle(struct vehicle *v) {
    // Calculate new position based on angle
    int16_t dx = 0;
    int16_t dy = 0;
    switch (v->angle) {
        case 0:
            dx = 1;
            break;
        case 1:
            dx = 1;
            dy = 1;
            break;
        case 2:
            dy = 1;
            break;
        case 3:
            dx = -1;
            dy = 1;
            break;
        case 4:
            dx = -1;
            break;
        case 5:
            dx = -1;
            dy = -1;
            break;
        case 6:
            dy = -1;
            break;
        case 7:
            dx = 1;
            dy = -1;
            break;
    }

    // Update position
    v->x += dx;
    v->y += dy;
}

// Print vehicle state
void print_vehicle_state(struct vehicle *v) {
    printf("Position: (%d, %d)\n", v->x, v->y);
    printf("Angle: %d\n", v->angle);
}

int main(void) {
    // Initialize vehicle
    struct vehicle v = init_vehicle();

    // Main loop
    while (1) {
        // Remote control input
        remote_control(&v);

        // Vehicle movement
        move_vehicle(&v);

        // Print vehicle state
        print_vehicle_state(&v);
    }

    return 0;
}