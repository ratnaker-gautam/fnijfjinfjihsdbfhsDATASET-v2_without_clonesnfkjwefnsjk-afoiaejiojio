//Falcon2-11B DATASET v1.0 Category: Classical Circuit Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>

#define INPUT 0
#define OUTPUT 1
#define RESET 2

#define ON 1
#define OFF 0

int main() {
    int input[3];
    int output[3];
    int reset = 0;

    // Initialize input and output arrays
    for (int i = 0; i < 3; i++) {
        input[i] = OFF;
        output[i] = OFF;
    }

    // Main loop
    while (1) {
        // Read input values
        input[0] = (reset == 1)? OFF : input[0];
        input[1] = (reset == 1)? OFF : input[1];
        input[2] = (reset == 1)? OFF : input[2];

        // Update output values based on input values
        if (input[0] == ON) {
            output[0] = ON;
        } else {
            output[0] = OFF;
        }

        if (input[1] == ON) {
            output[1] = ON;
        } else {
            output[1] = OFF;
        }

        if (input[2] == ON) {
            output[2] = ON;
        } else {
            output[2] = OFF;
        }

        // Print output values
        printf("Input: %d %d %d\n", input[0], input[1], input[2]);
        printf("Output: %d %d %d\n", output[0], output[1], output[2]);

        // Check for reset
        if (input[0] == ON && input[1] == ON && input[2] == ON) {
            reset = 1;
        }
    }
}