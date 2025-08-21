//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define GRAVITY 9.81
#define LINES 20
#define SPACE 12

typedef struct {
    float x, y;
    float velocity;
    float angle; // in radians
} WackyObject;

void initialize(WackyObject *obj) {
    obj->x = 0.0;
    obj->y = 0.0;
    obj->velocity = 25.0; // A speed that should put a smile on your face
    obj->angle = M_PI / 4; // 45 degrees, the optimal angle for a wacky trajectory
}

void updatePosition(WackyObject *obj, float time) {
    obj->x = obj->velocity * cos(obj->angle) * time;
    obj->y = obj->velocity * sin(obj->angle) * time - (0.5 * GRAVITY * time * time);

    // Let's make it wacky. If it goes below zero, it bounces like a rubber chicken!
    if (obj->y < 0) {
        obj->y = -obj->y * 0.8; // Bouncing with some energy loss
        obj->velocity *= 0.9; // Each bounce is a bit floppier
        sleep(1); // A dramatic pause
    }
}

void drawWackyObject(WackyObject obj) {
    // Clear screen
    printf("\033[H\033[J");

    // Set the position for the object
    int ground_line = LINES - 1;
    int object_line = ground_line - (int)(obj.y / SPACE);
    
    // Prevent it from setting beyond the ground
    if (object_line < 0) object_line = 0;

    // Draw Sky
    for (int i = 0; i < object_line; i++) {
        printf("\n");
    }
    
    // Draw Object
    printf("    O   \n");

    // Draw the ground
    printf("=========\n");
    printf("Wacky Physics Simulation: Bouncing like it's Friday Every Day!\n");
}

int main() {
    WackyObject obj;
    initialize(&obj);
    
    float time = 0.0;
    printf("Welcome to the Wacky Physics Simulation!\n");
    printf("Watch as our brave little object flies, falls, and flops!\n");
    
    while (1) {
        updatePosition(&obj, time);
        drawWackyObject(obj);
        time += 0.1; // Increment time, like your snack time
        sleep(100); // To make each update a little exciting
    }

    return 0;
}