//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define RED 0
#define GREEN 1
#define YELLOW 2
#define PED_RED 0
#define PED_GREEN 1

#define NS 0
#define EW 1

int main()
{
    int state = RED;
    int ped_state = PED_RED;
    int count = 0;
    int dir = NS;

    while(1)
    {
        printf("\n");
        printf("---------------------------------\n");
        printf("|                              |\n");
        printf("|                              |\n");
        printf("|                              |\n");
        printf("|                              |\n");
        printf("|                              |\n");
        printf("|                              |\n");
        printf("|                              |\n");
        printf("|                              |\n");
        printf("---------------------------------\n");

        if(state == RED)
        {
            printf("RED LIGHT ON\n");
        }
        else if(state == GREEN)
        {
            printf("GREEN LIGHT ON\n");
        }
        else if(state == YELLOW)
        {
            printf("YELLOW LIGHT ON\n");
        }

        if(ped_state == PED_RED)
        {
            printf("PEDESTRIAN RED LIGHT ON\n");
        }
        else if(ped_state == PED_GREEN)
        {
            printf("PEDESTRIAN GREEN LIGHT ON\n");
        }

        if(count == 10)
        {
            state = YELLOW;
            ped_state = PED_RED;
            count = 0;
        }
        else if(count == 20)
        {
            state = RED;
            ped_state = PED_GREEN;
            count = 0;
        }
        else if(count == 30)
        {
            state = GREEN;
            ped_state = PED_RED;
            count = 0;
        }
        else
        {
            count++;
        }

        if(dir == NS)
        {
            printf("NO TRAFFIC ALLOWED FROM NORTH TO SOUTH\n");
        }
        else if(dir == EW)
        {
            printf("NO TRAFFIC ALLOWED FROM EAST TO WEST\n");
        }

        if(count == 15)
        {
            dir = NS;
        }
        else if(count == 25)
        {
            dir = EW;
        }
    }

    return 0;
}