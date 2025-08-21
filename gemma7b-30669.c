//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Define the elevator floor numbers
    int floor_numbers[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Create an array of elevator cars
    struct elevator_car
    {
        int current_floor;
        int destination_floor;
        int passengers;
    } elevator_cars[2];

    // Initialize the elevator cars
    elevator_cars[0].current_floor = 0;
    elevator_cars[0].destination_floor = 5;
    elevator_cars[0].passengers = 2;

    elevator_cars[1].current_floor = 6;
    elevator_cars[1].destination_floor = 2;
    elevator_cars[1].passengers = 4;

    // Simulate the elevator movement
    for (int i = 0; i < 10; i++)
    {
        // Move the elevator cars towards their destinations
        for (int j = 0; j < 2; j++)
        {
            if (elevator_cars[j].current_floor != elevator_cars[j].destination_floor)
            {
                int direction = 0;

                if (elevator_cars[j].current_floor < elevator_cars[j].destination_floor)
                {
                    direction = 1;
                }
                else
                {
                    direction = -1;
                }

                elevator_cars[j].current_floor += direction;
            }
        }

        // Check if the elevator cars have reached their destinations
        for (int j = 0; j < 2; j++)
        {
            if (elevator_cars[j].current_floor == elevator_cars[j].destination_floor)
            {
                // Passengers depart
                elevator_cars[j].passengers = 0;

                // Reset the destination floor
                elevator_cars[j].destination_floor = floor_numbers[0];
            }
        }
    }

    return 0;
}