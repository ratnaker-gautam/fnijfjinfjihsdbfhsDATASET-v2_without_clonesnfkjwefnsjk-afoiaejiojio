//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_LANE 3

typedef struct Car
{
    int x, y, speed, lane;
    struct Car* next;
} Car;

void simulateTrafficFlow(Car* head)
{
    time_t t = time(NULL);
    while (time(NULL) - t < 10)
    {
        for (Car* car = head; car; car = car->next)
        {
            switch (car->lane)
            {
                case 0:
                    car->x++;
                    if (car->x >= MAX_LANE)
                        car->lane = 1;
                    break;
                case 1:
                    car->x--;
                    if (car->x <= 0)
                        car->lane = 0;
                    break;
            }

            car->speed++;
            if (car->speed > 5)
                car->speed = 5;
        }

        sleep(1);
    }
}

int main()
{
    Car* head = NULL;
    head = createCar(head);
    head = createCar(head);
    head = createCar(head);

    simulateTrafficFlow(head);

    return 0;
}

void createCar(Car* head)
{
    Car* newCar = malloc(sizeof(Car));
    newCar->x = 0;
    newCar->y = 0;
    newCar->speed = 1;
    newCar->lane = 0;
    newCar->next = head;
    head = newCar;

    return head;
}