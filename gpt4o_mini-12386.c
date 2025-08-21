//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: Ken Thompson
#include <stdio.h>
#include <unistd.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

void display_light(int light) {
    switch (light) {
        case RED:
            printf("\033[1;31m"); // Red color
            printf("     RED     \n");
            break;
        case YELLOW:
            printf("\033[1;33m"); // Yellow color
            printf("   YELLOW    \n");
            break;
        case GREEN:
            printf("\033[1;32m"); // Green color
            printf("    GREEN    \n");
            break;
        default:
            printf("Invalid light!\n");
    }
    printf("\033[0m"); // Reset color
}

void run_traffic_light() {
    int cycle = 0;

    while (1) {
        // Red light for 5 seconds
        display_light(RED);
        sleep(5);
        
        // Yellow light for 2 seconds
        display_light(YELLOW);
        sleep(2);
        
        // Green light for 5 seconds
        display_light(GREEN);
        sleep(5);
        
        // Cycle through the traffic lights
        cycle++;
        if (cycle % 10 == 0) {
            printf("\nTraffic light cycle count: %d\n", cycle);
        }
    }
}

int main() {
    printf("Starting Traffic Light Simulation:\n");
    run_traffic_light();
    
    return 0;
}