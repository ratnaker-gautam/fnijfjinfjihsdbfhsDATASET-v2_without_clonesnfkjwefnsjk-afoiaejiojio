//Code Llama-13B DATASET v1.0 Category: Performance-Critical Component ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define constants
#define MAX_SIZE 100000000
#define ITERATIONS 100000

// Define struct for performance critical component
typedef struct {
    int x;
    int y;
    int z;
} Component;

// Define function to calculate performance critical component
void calculate(Component* c) {
    int i, j, k;
    for (i = 0; i < ITERATIONS; i++) {
        for (j = 0; j < ITERATIONS; j++) {
            for (k = 0; k < ITERATIONS; k++) {
                c->x = c->x + 1;
                c->y = c->y + 2;
                c->z = c->z + 3;
            }
        }
    }
}

// Define function to initialize performance critical component
void init(Component* c) {
    c->x = 0;
    c->y = 0;
    c->z = 0;
}

// Define main function
int main() {
    // Declare variables
    Component c;
    int i, j, k;

    // Initialize performance critical component
    init(&c);

    // Calculate performance critical component
    calculate(&c);

    // Print result
    printf("x = %d\n", c.x);
    printf("y = %d\n", c.y);
    printf("z = %d\n", c.z);

    return 0;
}