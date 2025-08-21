//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: romantic
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>

#define G 9.81 // Acceleration due to gravity
#define TIME_STEP 0.1 // Time step for simulation
#define TOTAL_TIME 10.0 // Total time for simulation

typedef struct {
    float x, y; // Position coordinates
    float vx, vy; // Velocity components
    char name[30]; // Name of the object
} Object;

// Function to simulate romantic trajectory
void simulate_trajectory(Object *obj) {
    printf("As the sun sets, %s gracefully takes flight...\n", obj->name);
    printf("Initial position: (%.2f, %.2f)\n", obj->x, obj->y);
    printf("Initial velocity: (%.2f, %.2f)\n", obj->vx, obj->vy);
    printf("\n");

    float time = 0.0; // Start time
    while (time <= TOTAL_TIME) {
        // Update position
        obj->x += obj->vx * TIME_STEP;
        obj->y += obj->vy * TIME_STEP;

        // Update vertical velocity with the gentle pull of gravity
        obj->vy -= G * TIME_STEP;

        // Print the current position
        printf("At time %.2f, %s is at (%.2f, %.2f)\n", time, obj->name, obj->x, obj->y);
        sleep(1); // Pause for dramatic effect

        time += TIME_STEP; // Increment time
    }

    printf("\nAnd as the world spins beneath, %s reaches the ground...\n", obj->name);
}

// Function to create a romantic object
Object create_object(const char *name, float startX, float startY, float startVx, float startVy) {
    Object obj;
    strncpy(obj.name, name, sizeof(obj.name) - 1);
    obj.name[sizeof(obj.name) - 1] = '\0'; // Null-terminate
    obj.x = startX;
    obj.y = startY;
    obj.vx = startVx;
    obj.vy = startVy;
    return obj;
}

int main() {
    // Embracing the creation of our romantic object
    Object myLove = create_object("Eleanor", 0.0, 0.0, 2.0, 5.0);
    simulate_trajectory(&myLove);

    printf("And so Eleanor's journey reminds us,\n");
    printf("That love, much like physics, is beautifully unpredictable...\n");
    
    return 0;
}