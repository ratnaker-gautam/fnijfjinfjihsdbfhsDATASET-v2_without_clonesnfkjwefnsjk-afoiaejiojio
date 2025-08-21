//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_LIGHTS 20
#define RED_LIGHT 0
#define GREEN_LIGHT 1

//Structure for roads
typedef struct road{
    int length;
    int speed_limit;
    int num_cars;
}road;

//Structure for cars
typedef struct car{
    int id;
    int current_road;
    int current_position;
    int destination_road;
    int destination_position;
    int speed;
}car;

//Structure for traffic lights
typedef struct traffic_light{
    int road_id;
    int state;
}traffic_light;

road roads[MAX_ROADS];
car cars[MAX_CARS];
traffic_light lights[MAX_LIGHTS];

void init_roads(){
    int i;
    for(i=0;i<MAX_ROADS;i++){
        roads[i].length=rand()%100+1;
        roads[i].speed_limit=rand()%50+10;
        roads[i].num_cars=0;
    }
}

void init_cars(){
    int i;
    for(i=0;i<MAX_CARS;i++){
        cars[i].id=i;
        cars[i].current_road=-1;
        cars[i].current_position=0;
        cars[i].destination_road=-1;
        cars[i].destination_position=0;
        cars[i].speed=rand()%10+1;
    }
}

void init_lights(){
    int i;
    for(i=0;i<MAX_LIGHTS;i++){
        lights[i].road_id=rand()%MAX_ROADS;
        lights[i].state=RED_LIGHT;
    }
}

void move_cars(){
    int i;
    for(i=0;i<MAX_CARS;i++){
        if(cars[i].current_road>=0){
            cars[i].current_position+=cars[i].speed;
            if(cars[i].current_position>=roads[cars[i].current_road].length){
                cars[i].current_road=-1;
                cars[i].current_position=0;
            }
        }
    }
}

void change_lights(){
    int i;
    for(i=0;i<MAX_LIGHTS;i++){
        if(lights[i].state==RED_LIGHT){
            lights[i].state=GREEN_LIGHT;
        }
        else{
            lights[i].state=RED_LIGHT;
        }
    }
}

int main(){
    srand(time(NULL));
    init_roads();
    init_cars();
    init_lights();

    while(1){
        move_cars();
        change_lights();
    }

    return 0;
}