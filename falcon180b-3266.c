//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Alan Turing
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define BAG_SIZE 50
#define BAG_WEIGHT 20

typedef struct{
    int id;
    int destination;
}Bag;

Bag bags[NUM_BAGS];

void initialize(){
    int i;
    for(i=0;i<NUM_BAGS;i++){
        bags[i].id = i+1;
        bags[i].destination = rand()%NUM_DESTINATIONS+1;
    }
}

void print_bag(Bag bag){
    printf("Bag %d is going to destination %d\n",bag.id,bag.destination);
}

void sort_bags(){
    int i,j;
    Bag temp;
    for(i=0;i<NUM_BAGS-1;i++){
        for(j=i+1;j<NUM_BAGS;j++){
            if(bags[i].destination > bags[j].destination){
                temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void load_bag(int id,int destination){
    int i;
    for(i=0;i<NUM_BAGS;i++){
        if(bags[i].id == id && bags[i].destination == destination){
            printf("Bag %d loaded onto the plane\n",id);
            return;
        }
    }
    printf("Bag %d not found\n",id);
}

void unload_bag(int id,int destination){
    int i;
    for(i=0;i<NUM_BAGS;i++){
        if(bags[i].id == id && bags[i].destination == destination){
            printf("Bag %d unloaded from the plane\n",id);
            return;
        }
    }
    printf("Bag %d not found\n",id);
}

int main(){
    srand(time(NULL));
    initialize();
    sort_bags();
    int i;
    for(i=0;i<NUM_BAGS;i++){
        print_bag(bags[i]);
    }
    return 0;
}