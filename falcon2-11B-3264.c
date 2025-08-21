//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define LENGTH 100
#define SPEED 5

int main(int argc, char *argv[])
{
    int car_x = 0;
    int car_y = 0;
    int move_x = 0;
    int move_y = 0;

    char command[LENGTH];

    while (1)
    {
        printf("Enter your command (left/right/up/down/quit): ");
        fgets(command, LENGTH, stdin);
        command[strcspn(command, "\n")] = '\0'; // Remove the newline character

        if (strcmp(command, "quit") == 0)
            break;
        else if (strcmp(command, "left") == 0)
        {
            move_x = -SPEED;
            move_y = 0;
        }
        else if (strcmp(command, "right") == 0)
        {
            move_x = SPEED;
            move_y = 0;
        }
        else if (strcmp(command, "up") == 0)
        {
            move_x = 0;
            move_y = SPEED;
        }
        else if (strcmp(command, "down") == 0)
        {
            move_x = 0;
            move_y = -SPEED;
        }
        else
        {
            printf("Invalid command\n");
        }

        car_x += move_x;
        car_y += move_y;

        if (car_x < 0 || car_x >= LENGTH || car_y < 0 || car_y >= LENGTH)
        {
            printf("Out of bounds!\n");
            break;
        }

        printf("Car position: (%d, %d)\n", car_x, car_y);

        usleep(100000); // Wait for 100ms before updating the position
    }

    return 0;
}