//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Alan Turing
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define SIZE 100
#define BAGGAGES 5

typedef struct baggage{
    int id;
    int destination;
    int weight;
    int time;
}baggage;

void initialize(baggage *b, int size){
    for(int i=0;i<size;i++){
        b[i].id = i+1;
        b[i].destination = rand()%3+1;
        b[i].weight = rand()%10+1;
        b[i].time = rand()%10+1;
    }
}

void print_baggage(baggage *b, int size){
    for(int i=0;i<size;i++){
        printf("ID: %d\tDestination: %d\tWeight: %d\tTime: %d\n",b[i].id,b[i].destination,b[i].weight,b[i].time);
    }
}

void sort(baggage *b, int size, int (*compare)(const void *, const void *)){
    qsort(b,size,sizeof(baggage),compare);
}

int compare_time(const void *a, const void *b){
    baggage *c = (baggage*)a;
    baggage *d = (baggage*)b;
    return (c->time - d->time);
}

void simulate(baggage *b, int size){
    printf("Simulating baggage handling process...\n");
    for(int i=0;i<size;i++){
        printf("Baggage %d is being processed...\n",b[i].id);
        sleep(b[i].time);
    }
    printf("All baggages have been processed!\n");
}

int main(){
    baggage b[SIZE];
    srand(time(NULL));
    initialize(b,SIZE);
    print_baggage(b,SIZE);
    sort(b,SIZE,compare_time);
    simulate(b,SIZE);
    return 0;
}