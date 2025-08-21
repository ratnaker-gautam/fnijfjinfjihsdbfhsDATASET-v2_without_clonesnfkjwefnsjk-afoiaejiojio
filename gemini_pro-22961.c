//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// ASCII art for a retro car
const char *car = "   .----,   ___\n  .' -  __.'`.  `'--..__\n /  _.-'  _.'  | _.-' _  \\\n:--'  __,'` '--. |     \n   `---'        `'--..__\n                 (_.-'_)_\_";

// Function to print the car at a given position
void print_car(int x, int y) {
    printf("\033[%d;%dH%s\n", y, x, car);
}

// Function to simulate GPS navigation
void gps_navigation() {
    // Initialize the GPS coordinates
    int x = 50, y = 20;

    // Create a loop to simulate the GPS navigation
    while (1) {
        // Get the user input
        char c = getchar();

        // Update the GPS coordinates based on the user input
        switch (c) {
            case 'w':
                y--;
                break;
            case 'a':
                x--;
                break;
            case 's':
                y++;
                break;
            case 'd':
                x++;
                break;
            case 'q':
                exit(0);
        }

        // Print the car at the updated position
        print_car(x, y);
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Start the GPS navigation simulation
    gps_navigation();

    return 0;
}