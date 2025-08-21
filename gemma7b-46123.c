//Gemma-7B DATASET v1.0 Category: Traffic Light Controller ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{

    // Traffic light controller
    int traffic_light_controller(int current_state, int target_state)
    {
        int next_state = -1;
        switch (current_state)
        {
            case 0:
                next_state = target_state == 1 ? 1 : 2;
                break;
            case 1:
                next_state = target_state == 2 ? 2 : 0;
                break;
            case 2:
                next_state = target_state == 0 ? 0 : 1;
                break;
        }
        return next_state;
    }

    // Simulate traffic light controller
    int main_loop()
    {
        int current_state = 0;
        int target_state = 0;

        // Simulate traffic light controller for 10 iterations
        for (int i = 0; i < 10; i++)
        {
            target_state = rand() % 2;
            current_state = traffic_light_controller(current_state, target_state);

            // Print current state
            switch (current_state)
            {
                case 0:
                    printf("Current state: Red\n");
                    break;
                case 1:
                    printf("Current state: Yellow\n");
                    break;
                case 2:
                    printf("Current state: Green\n");
                    break;
            }
            printf("Target state: ");
            switch (target_state)
            {
                case 0:
                    printf("Red\n");
                    break;
                case 1:
                    printf("Yellow\n");
                    break;
                case 2:
                    printf("Green\n");
                    break;
            }
            printf("\n");
        }

        return 0;
    }

    main_loop();

    return 0;
}