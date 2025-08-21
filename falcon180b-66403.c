//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: Romeo and Juliet
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define NUM_FLOORS 10

//structure for elevator
struct elevator{
    int current_floor;
    int destination_floor;
    int direction;
};

//structure for request
struct request{
    int source_floor;
    int destination_floor;
    int priority;
};

//function prototypes
void elevator_movement(struct elevator*, struct request*);
void request_generation(struct request*, int);
int main(){
    srand(time(NULL));
    struct elevator elevator;
    elevator.current_floor = 0;
    elevator.destination_floor = 0;
    elevator.direction = 0;
    struct request request;
    int i;
    for(i=0;i<NUM_FLOORS;i++){
        request_generation(&request, i);
        elevator_movement(&elevator, &request);
    }
    return 0;
}

//function to move elevator based on request
void elevator_movement(struct elevator* e, struct request* r){
    if(e->current_floor == e->destination_floor && e->direction == 0){
        e->current_floor = r->destination_floor;
        e->destination_floor = 0;
        e->direction = 1;
    }
    else if(e->current_floor == e->destination_floor && e->direction == 1){
        e->current_floor = r->destination_floor;
        e->destination_floor = 0;
        e->direction = 0;
    }
    else if(e->current_floor < e->destination_floor && e->direction == 0){
        e->current_floor++;
    }
    else if(e->current_floor > e->destination_floor && e->direction == 1){
        e->current_floor--;
    }
}

//function to generate requests
void request_generation(struct request* r, int floor){
    r->source_floor = floor;
    r->destination_floor = rand()%NUM_FLOORS;
    r->priority = rand()%3;
}