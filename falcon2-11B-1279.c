//Falcon2-11B DATASET v1.0 Category: Classical Circuit Simulator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

// Circuit diagram:
//
//   +---------+
//   |         |
//   |         |
//   |         |
//   |         |
//   |         |
//   +---------+
//         |
//   +-----+   +-----+
//   |  LED |   | Resistor |
//   +-----+   +-----+
//         |
//         |
//   +---------+
//
//   +---+   +---+
//   |   |   |   |
//   |   |   |   |
//   |   |   |   |
//   |   |   |   |
//   |   |   |   |
//   +---+   +---+
//         |
//   +------+   +------+
//   |  Push Button |   | Push Button |
//   +------+   +------+
//         |
//         |
//   +---------+
//
// When the push button is pressed, the LED turns on, and the resistor limits the current to a safe level.

int main() {
    // Initialize LED and push button pins as outputs
    int led_pin = 13;
    int button_pin = 12;
    printf("LED: %d\n", led_pin);
    printf("Button: %d\n", button_pin);

    // Set the LED pin as an output
    printf("Setting LED pin %d as an output...\n", led_pin);
    printf("LED: %d\n", led_pin);

    // Set the button pin as an input
    printf("Setting button pin %d as an input...\n", button_pin);
    printf("Button: %d\n", button_pin);

    // Simulate a button press
    printf("Simulating button press...\n");
    printf("LED: %d\n", led_pin);

    // Simulate the LED turning on
    printf("Simulating LED turning on...\n");
    printf("LED: %d\n", led_pin);

    // Simulate the resistor limiting the current
    printf("Simulating resistor limiting the current...\n");
    printf("LED: %d\n", led_pin);

    // Simulate the button being released
    printf("Simulating button release...\n");
    printf("LED: %d\n", led_pin);

    return 0;
}