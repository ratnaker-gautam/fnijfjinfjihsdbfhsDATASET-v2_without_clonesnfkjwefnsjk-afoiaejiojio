//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: satisfied
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define N 10 //number of roads
#define M 20 //number of cars
#define T 50 //time in seconds

int road[N], car[M], car_pos[M], speed[M], i, j, k, l, count=0;

void init()
{
    for(i=0; i<N; i++)
        road[i] = 0;
    for(i=0; i<M; i++)
    {
        car[i] = rand()%N;
        car_pos[i] = car[i];
        speed[i] = rand()%5+1;
    }
}

void move_car(int car_no)
{
    int next_road = (car_pos[car_no]+speed[car_no])%N;
    if(next_road!= car_pos[car_no])
    {
        if(road[next_road] == 0)
        {
            road[next_road] = 1;
            road[car_pos[car_no]] = 0;
            car_pos[car_no] = next_road;
        }
        else
        {
            for(k=0; k<T; k++)
            {
                if(road[next_road] == 0)
                {
                    road[next_road] = 1;
                    road[car_pos[car_no]] = 0;
                    car_pos[car_no] = next_road;
                    break;
                }
                else if(k==T-1)
                {
                    printf("Car %d failed to move\n", car_no+1);
                    count++;
                }
            }
        }
    }
    else
    {
        road[car_pos[car_no]] = 0;
        car_pos[car_no] = (car_pos[car_no]+1)%N;
        road[car_pos[car_no]] = 1;
    }
}

void simulate()
{
    int i;
    srand(time(NULL));
    init();
    printf("Initial positions of cars:\n");
    for(i=0; i<M; i++)
        printf("Car %d at road %d\n", i+1, car[i]);
    for(i=0; i<T; i++)
    {
        for(j=0; j<M; j++)
        {
            move_car(j);
        }
        printf("\n");
        for(j=0; j<N; j++)
        {
            if(road[j] == 1)
                printf("X");
            else
                printf("-");
        }
        printf("\n");
    }
    printf("Number of failed moves: %d\n", count);
}

int main()
{
    simulate();
    return 0;
}