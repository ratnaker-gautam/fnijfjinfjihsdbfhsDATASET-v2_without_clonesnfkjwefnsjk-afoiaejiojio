//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: shocked
// Mind-Boggling Traffic Light Controller!

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <signal.h>

// Light Colors
#define RED "\x1b[31m"
#define GREEN "\x1b[32m"
#define YELLOW "\x1b[33m"
#define DEFAULT "\x1b[0m"

// Light States
typedef enum {
    RED_LIGHT,
    GREEN_LIGHT,
    YELLOW_LIGHT
} light_state;

// Global Variables
volatile sig_atomic_t should_stop = false;

// Function Prototypes
void signal_handler(int signum);
void print_traffic_light(light_state state);

// Main Function
int main() {
    // Register Signal Handler
    signal(SIGINT, signal_handler);

    // Initialize Light States
    light_state north_south_state = RED_LIGHT;
    light_state east_west_state = RED_LIGHT;

    // Main Loop
    while (!should_stop) {
        // Handle North-South Traffic
        switch (north_south_state) {
            case RED_LIGHT:
                print_traffic_light(RED_LIGHT);
                sleep(10);
                north_south_state = GREEN_LIGHT;
                break;
            case GREEN_LIGHT:
                print_traffic_light(GREEN_LIGHT);
                sleep(15);
                north_south_state = YELLOW_LIGHT;
                break;
            case YELLOW_LIGHT:
                print_traffic_light(YELLOW_LIGHT);
                sleep(5);
                north_south_state = RED_LIGHT;
                break;
        }

        // Handle East-West Traffic
        switch (east_west_state) {
            case RED_LIGHT:
                print_traffic_light(RED_LIGHT);
                sleep(5);
                east_west_state = GREEN_LIGHT;
                break;
            case GREEN_LIGHT:
                print_traffic_light(GREEN_LIGHT);
                sleep(10);
                east_west_state = YELLOW_LIGHT;
                break;
            case YELLOW_LIGHT:
                print_traffic_light(YELLOW_LIGHT);
                sleep(5);
                east_west_state = RED_LIGHT;
                break;
        }
    }

    return 0;
}

// Signal Handler
void signal_handler(int signum) {
    should_stop = true;
}

// Print Traffic Light
void print_traffic_light(light_state state) {
    printf("\n\n");
    printf("  ____________________________\n");
    printf(" /|                            |\\\n");
    switch (state) {
        case RED_LIGHT:
            printf(" |                           | |\n");
            printf(" |   %sRED%s                     | |\n", RED, DEFAULT);
            printf(" |                           | |\n");
            break;
        case GREEN_LIGHT:
            printf(" |                           | |\n");
            printf(" |   %sGREEN%s                   | |\n", GREEN, DEFAULT);
            printf(" |                           | |\n");
            break;
        case YELLOW_LIGHT:
            printf(" |                           | |\n");
            printf(" |   %sYELLOW%s                  | |\n", YELLOW, DEFAULT);
            printf(" |                           | |\n");
            break;
    }
    printf(" /|                            |\\\n");
    printf("  ------------------------------\n");
    printf("\n");
}