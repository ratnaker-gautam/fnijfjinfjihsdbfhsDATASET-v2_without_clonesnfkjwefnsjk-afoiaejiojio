//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: interoperable
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define N 10 //number of roads
#define M 20 //number of vehicles
#define T 50 //simulation time

//structure for vehicles
struct vehicle{
    int id;
    int speed;
    int position;
    int direction;
    int waiting_time;
};

void init_vehicles(struct vehicle *vehicles, int num_vehicles){
    int i;
    for(i=0; i<num_vehicles; i++){
        vehicles[i].id = i+1;
        vehicles[i].speed = rand()%10+1;
        vehicles[i].position = rand()%N;
        vehicles[i].direction = rand()%2;
        vehicles[i].waiting_time = 0;
    }
}

void print_vehicles(struct vehicle *vehicles, int num_vehicles){
    int i;
    for(i=0; i<num_vehicles; i++){
        printf("Vehicle %d: position = %d, speed = %d, direction = %d, waiting time = %d\n", vehicles[i].id, vehicles[i].position, vehicles[i].speed, vehicles[i].direction, vehicles[i].waiting_time);
    }
}

void move_vehicles(struct vehicle *vehicles, int num_vehicles){
    int i;
    for(i=0; i<num_vehicles; i++){
        if(vehicles[i].direction == 0){ //moving right
            if(vehicles[i].position < N-1){ //not reached the end
                vehicles[i].position++;
            }else{ //reached the end, change direction
                vehicles[i].direction = 1;
            }
        }else{ //moving left
            if(vehicles[i].position > 0){ //not reached the end
                vehicles[i].position--;
            }else{ //reached the end, change direction
                vehicles[i].direction = 0;
            }
        }
        if(vehicles[i].position == 0 || vehicles[i].position == N-1){ //reached the intersection
            vehicles[i].waiting_time++;
        }else{ //not at intersection
            vehicles[i].waiting_time = 0;
        }
    }
}

int main(){
    srand(time(NULL)); //initialize random seed
    struct vehicle vehicles[M];
    init_vehicles(vehicles, M);

    int i;
    for(i=0; i<T; i++){ //simulate for T seconds
        printf("Simulation at %d seconds:\n", i);
        print_vehicles(vehicles, M);
        move_vehicles(vehicles, M);
    }

    return 0;
}