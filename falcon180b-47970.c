//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: authentic
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define MAX 100

int temp[MAX];
int humidity[MAX];
int pressure[MAX];
int wind_speed[MAX];

void init()
{
    int i;
    for(i=0;i<MAX;i++)
    {
        temp[i] = rand()%40 + 1;
        humidity[i] = rand()%90 + 10;
        pressure[i] = rand()%30 + 70;
        wind_speed[i] = rand()%20 + 1;
    }
}

void display()
{
    int i;
    for(i=0;i<MAX;i++)
    {
        printf("Day %d: Temperature = %d C, Humidity = %d %, Pressure = %d hPa, Wind Speed = %d km/h\n",i+1,temp[i],humidity[i],pressure[i],wind_speed[i]);
    }
}

void main()
{
    srand(time(NULL));
    init();
    int choice;
    do
    {
        printf("\n1. Display Weather\n2. Exit\n");
        scanf("%d",&choice);
        switch(choice)
        {
            case 1:
                display();
                break;
            case 2:
                exit(0);
            default:
                printf("Invalid Choice\n");
        }
    }while(choice!=2);
}