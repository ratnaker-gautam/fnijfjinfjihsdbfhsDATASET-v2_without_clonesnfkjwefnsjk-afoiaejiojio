//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: paranoid
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_TRAFFIC_LIGHT 3
#define MAX_ROAD_LENGTH 100

typedef struct Car
{
    int x, y, direction, speed;
} Car;

typedef struct TrafficLight
{
    int current_state, next_state;
} TrafficLight;

TrafficLight traffic_lights[MAX_TRAFFIC_LIGHT];
Car cars[MAX_CARS];

void initialize_traffic_lights()
{
    for (int i = 0; i < MAX_TRAFFIC_LIGHT; i++)
    {
        traffic_lights[i].current_state = traffic_lights[i].next_state = 0;
    }
}

void initialize_cars()
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].x = rand() % MAX_ROAD_LENGTH;
        cars[i].y = rand() % MAX_ROAD_LENGTH;
        cars[i].direction = rand() % 4;
        cars[i].speed = rand() % 5;
    }
}

void simulate_traffic_flow()
{
    time_t start_time = time(NULL);

    while (time(NULL) - start_time < 10)
    {
        for (int i = 0; i < MAX_CARS; i++)
        {
            switch (cars[i].direction)
            {
                case 0:
                    cars[i].x++;
                    break;
                case 1:
                    cars[i].x--;
                    break;
                case 2:
                    cars[i].y++;
                    break;
                case 3:
                    cars[i].y--;
                    break;
            }

            if (cars[i].x == MAX_ROAD_LENGTH || cars[i].x == 0)
            {
                cars[i].direction = (cars[i].direction + 1) % 4;
            }

            if (cars[i].y == MAX_ROAD_LENGTH || cars[i].y == 0)
            {
                cars[i].direction = (cars[i].direction + 1) % 4;
            }
        }

        for (int i = 0; i < MAX_TRAFFIC_LIGHT; i++)
        {
            traffic_lights[i].current_state = traffic_lights[i].next_state;
        }

        sleep(1);
    }
}

int main()
{
    initialize_traffic_lights();
    initialize_cars();
    simulate_traffic_flow();

    return 0;
}