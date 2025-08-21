//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: multi-threaded
#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>

//Structure for the data to be stored in the fitness tracker
typedef struct{
    char name[20];
    int steps;
    int calories;
    int distance;
    float heart_rate;
}fitness_data;

//Function to be executed by the thread
void *track_fitness(void *param){
    fitness_data *data = (fitness_data*)param;
    int i;
    for(i=0;i<10;i++){
        //Simulating the tracking of fitness data
        data->steps += 100;
        data->calories += 10;
        data->distance += 1;
        data->heart_rate += 0.5;
        sleep(1);
    }
    printf("Thread %d has finished tracking fitness data for %s\n",(int)pthread_self(),data->name);
    pthread_exit(0);
}

//Main function
int main(){
    pthread_t threads[5];
    fitness_data data[5];
    int i;
    for(i=0;i<5;i++){
        //Initializing the fitness data
        sprintf(data[i].name,"User %d",i+1);
        data[i].steps = 0;
        data[i].calories = 0;
        data[i].distance = 0;
        data[i].heart_rate = 0;
        //Creating the thread
        pthread_create(&threads[i],NULL,track_fitness,(void*)&data[i]);
    }
    //Waiting for the threads to finish
    for(i=0;i<5;i++){
        pthread_join(threads[i],NULL);
    }
    return 0;
}