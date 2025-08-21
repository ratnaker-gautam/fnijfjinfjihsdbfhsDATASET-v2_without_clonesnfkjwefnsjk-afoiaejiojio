//Gemma-7B DATASET v1.0 Category: Traffic Light Controller ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

void main()
{

    int traffic_light_controller()
    {
        int current_state = 0;
        int next_state = 1;
        int timer = 0;

        while (1)
        {
            switch (current_state)
            {
                case 0:
                    printf("The light is red.\n");
                    timer++;
                    if (timer == 5)
                    {
                        next_state = 1;
                        current_state = next_state;
                        timer = 0;
                    }
                    break;

                case 1:
                    printf("The light is yellow.\n");
                    timer++;
                    if (timer == 2)
                    {
                        next_state = 2;
                        current_state = next_state;
                        timer = 0;
                    }
                    break;

                case 2:
                    printf("The light is green.\n");
                    timer++;
                    if (timer == 3)
                    {
                        next_state = 0;
                        current_state = next_state;
                        timer = 0;
                    }
                    break;
            }
        }
    }

    traffic_light_controller();

    return 0;
}