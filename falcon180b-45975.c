//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GREEN_TIME 10
#define YELLOW_TIME 5
#define RED_TIME 15
#define TOTAL_TIME (GREEN_TIME + YELLOW_TIME + RED_TIME)

void traffic_light_controller() {
    int current_time = 0;
    char current_state = 'G';
    printf("Traffic Light Controller\n");
    while (1) {
        switch (current_state) {
            case 'G':
                printf("Current state: Green\n");
                current_time += GREEN_TIME;
                if (current_time >= TOTAL_TIME) {
                    current_time = 0;
                    current_state = 'Y';
                }
                break;
            case 'Y':
                printf("Current state: Yellow\n");
                current_time += YELLOW_TIME;
                if (current_time >= TOTAL_TIME) {
                    current_time = 0;
                    current_state = 'R';
                }
                break;
            case 'R':
                printf("Current state: Red\n");
                current_time += RED_TIME;
                if (current_time >= TOTAL_TIME) {
                    current_time = 0;
                    current_state = 'G';
                }
                break;
            default:
                printf("Error: Invalid state\n");
                exit(1);
        }
        sleep(1);
    }
}

int main() {
    srand(time(NULL));
    int num_iterations = rand() % 10 + 1;
    for (int i = 0; i < num_iterations; i++) {
        printf("Iteration %d\n", i + 1);
        traffic_light_controller();
        printf("\n");
    }
    return 0;
}