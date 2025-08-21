//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: systematic
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define MAX 20
#define RED 'r'
#define GREEN 'g'
#define YELLOW 'y'

struct traffic_light
{
    char state;
    int countdown;
};

void init(struct traffic_light lights[])
{
    int i;
    for(i=0;i<MAX;i++)
    {
        lights[i].state=RED;
        lights[i].countdown=30;
    }
}

void update(struct traffic_light lights[], int index)
{
    switch(lights[index].state)
    {
        case RED:
            lights[index].state=GREEN;
            lights[index].countdown=30;
            break;
        case GREEN:
            lights[index].state=YELLOW;
            lights[index].countdown=5;
            break;
        case YELLOW:
            lights[index].state=RED;
            lights[index].countdown=30;
            break;
    }
}

void print_lights(struct traffic_light lights[])
{
    int i;
    for(i=0;i<MAX;i++)
    {
        printf("%c ",lights[i].state);
    }
}

void main()
{
    struct traffic_light lights[MAX];
    int i,j,index;
    init(lights);
    while(1)
    {
        system("clear");
        printf("Traffic Flow Simulation\n\n");
        for(i=0;i<MAX;i++)
        {
            printf("Intersection %d:\n",i+1);
            print_lights(lights);
        }
        printf("\n");
        for(i=0;i<MAX;i++)
        {
            update(lights,i);
        }
        for(i=0;i<MAX;i++)
        {
            printf("Intersection %d:\n",i+1);
            print_lights(lights);
        }
        printf("\n\nPress any key to continue...");
        scanf("%d",&j);
        getchar();
    }
}