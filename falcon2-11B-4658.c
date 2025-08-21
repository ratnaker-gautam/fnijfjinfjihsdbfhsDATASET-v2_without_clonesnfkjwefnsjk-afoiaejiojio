//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: modular
#include <stdio.h>
#include <stdlib.h>

// Initialize the traffic light controller
void initialize(int* red, int* yellow, int* green) {
    *red = 10;
    *yellow = 10;
    *green = 10;
}

// Update the traffic light controller
void update(int* red, int* yellow, int* green) {
    // Update the timer for the current color
    if (*red > 0) {
        *red -= 1;
    }
    if (*yellow > 0) {
        *yellow -= 1;
    }
    if (*green > 0) {
        *green -= 1;
    }

    // Change the color if the timer has expired
    if (*red == 0) {
        *red = 10;
        *green = 10;
        *yellow = 10;
    }
    if (*yellow == 0) {
        *red = 10;
        *green = 10;
        *yellow = 10;
    }
    if (*green == 0) {
        *red = 10;
        *green = 10;
        *yellow = 10;
    }
}

// Output the current status of the traffic light controller
void output(int* red, int* yellow, int* green) {
    printf("Red: %d Yellow: %d Green: %d\n", *red, *yellow, *green);
}

int main() {
    int red, yellow, green;
    initialize(&red, &yellow, &green);

    while (1) {
        update(&red, &yellow, &green);
        output(&red, &yellow, &green);
        printf("\n");
    }

    return 0;
}