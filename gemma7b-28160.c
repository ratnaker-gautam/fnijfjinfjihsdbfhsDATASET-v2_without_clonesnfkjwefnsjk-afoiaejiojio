//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    // Traffic Light Controller
    int traffic_light_controller = 0;

    // Car Variables
    int car_position = 0;
    int car_speed = 5;
    int car_direction = 1;

    // Road Variables
    int road_length = 100;
    int lane_width = 3;

    // Timer Variables
    int timer = 0;
    int timer_speed = 1;

    // Simulation Loop
    while (car_position < road_length)
    {
        // Update Timer
        timer++;

        // Traffic Light Control
        if (timer % timer_speed == 0)
        {
            traffic_light_controller = (traffic_light_controller + 1) % 3;
        }

        // Car Movement
        switch (traffic_light_controller)
        {
            case 0:
                car_direction = 1;
                break;
            case 1:
                car_direction = -1;
                break;
            case 2:
                car_direction = 0;
                break;
        }

        // Update Car Position
        car_position += car_speed * car_direction * timer / timer_speed;

        // Draw Road and Car
        for (int i = 0; i < road_length; i++)
        {
            for (int j = 0; j < lane_width; j++)
            {
                if (i == car_position && j == car_direction)
                {
                    printf("C");
                }
                else
                {
                    printf(".");
                }
            }
            printf("\n");
        }

        // Sleep for a while
        sleep(0.1);
    }

    return 0;
}