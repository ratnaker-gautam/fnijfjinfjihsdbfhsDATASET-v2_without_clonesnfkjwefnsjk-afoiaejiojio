//Code Llama-13B DATASET v1.0 Category: Robot movement control ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    // Declare variables
    int x = 0;
    int y = 0;
    int z = 0;
    int speed = 10;

    // Move robot forward
    printf("Moving robot forward\n");
    for (x = 0; x < 10; x++) {
        printf("X: %d\n", x);
        sleep(1);
    }

    // Move robot backward
    printf("Moving robot backward\n");
    for (x = 0; x > -10; x--) {
        printf("X: %d\n", x);
        sleep(1);
    }

    // Move robot left
    printf("Moving robot left\n");
    for (y = 0; y < 10; y++) {
        printf("Y: %d\n", y);
        sleep(1);
    }

    // Move robot right
    printf("Moving robot right\n");
    for (y = 0; y > -10; y--) {
        printf("Y: %d\n", y);
        sleep(1);
    }

    // Move robot up
    printf("Moving robot up\n");
    for (z = 0; z < 10; z++) {
        printf("Z: %d\n", z);
        sleep(1);
    }

    // Move robot down
    printf("Moving robot down\n");
    for (z = 0; z > -10; z--) {
        printf("Z: %d\n", z);
        sleep(1);
    }

    return 0;
}