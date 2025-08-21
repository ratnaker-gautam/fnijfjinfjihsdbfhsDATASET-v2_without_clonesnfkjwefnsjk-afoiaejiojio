//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Define colors for traffic lights
    const char* GREEN = "green";
    const char* YELLOW = "yellow";
    const char* RED = "red";
    
    // Define time intervals for each color
    const int GREEN_INTERVAL = 30;
    const int YELLOW_INTERVAL = 5;
    const int RED_INTERVAL = 30;
    
    // Define the current color and time
    int current_color = 0; // 0 = green, 1 = yellow, 2 = red
    int current_time = 0;
    
    while (1) {
        // Print the current color and time
        printf("Current color: %s\n", current_color == 0? GREEN : (current_color == 1? YELLOW : RED));
        printf("Current time: %d\n", current_time);
        
        // Calculate the next color and time
        switch (current_color) {
            case 0: // green
                current_time += GREEN_INTERVAL;
                if (current_time >= 60) {
                    current_time -= 60;
                    current_color = 1;
                }
                break;
            case 1: // yellow
                current_time += YELLOW_INTERVAL;
                if (current_time >= 30) {
                    current_time -= 30;
                    current_color = 2;
                }
                break;
            case 2: // red
                current_time += RED_INTERVAL;
                if (current_time >= 60) {
                    current_time -= 60;
                    current_color = 0;
                }
                break;
        }
        
        // Wait for a second before updating the color and time
        sleep(1);
    }
    
    return 0;
}