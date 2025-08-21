//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    // Initialize random seed
    srand(time(NULL));

    // Define traffic light states
    enum traffic_light_state { RED, YELLOW, GREEN };

    // Define traffic light data structure
    struct traffic_light {
        enum traffic_light_state state;
        int duration;
        int countdown;
    };

    // Initialize traffic lights
    struct traffic_light lights[4];
    for (int i = 0; i < 4; i++) {
        lights[i].state = RED;
        lights[i].duration = rand() % 6 + 3; // Random duration between 3 and 8 seconds
        lights[i].countdown = lights[i].duration;
    }

    // Main loop
    while (1) {
        // Print current state of traffic lights
        printf("Current state of traffic lights:\n");
        for (int i = 0; i < 4; i++) {
            switch (lights[i].state) {
                case RED:
                    printf("Light %d: Red (%d seconds remaining)\n", i + 1, lights[i].countdown);
                    break;
                case YELLOW:
                    printf("Light %d: Yellow (%d seconds remaining)\n", i + 1, lights[i].countdown);
                    break;
                case GREEN:
                    printf("Light %d: Green (%d seconds remaining)\n", i + 1, lights[i].countdown);
                    break;
            }
        }

        // Update traffic light states
        for (int i = 0; i < 4; i++) {
            switch (lights[i].state) {
                case RED:
                    if (lights[i].countdown == 0) {
                        lights[i].state = GREEN;
                        lights[i].countdown = lights[i].duration;
                    } else {
                        lights[i].countdown--;
                    }
                    break;
                case YELLOW:
                    if (lights[i].countdown == 0) {
                        lights[i].state = RED;
                        lights[i].countdown = lights[i].duration;
                    } else {
                        lights[i].countdown--;
                    }
                    break;
                case GREEN:
                    if (lights[i].countdown == 0) {
                        lights[i].state = YELLOW;
                        lights[i].countdown = lights[i].duration;
                    } else {
                        lights[i].countdown--;
                    }
                    break;
            }
        }

        // Delay for 1 second
        sleep(1);
    }

    return 0;
}