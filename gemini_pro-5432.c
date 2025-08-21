//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: dynamic
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <pthread.h>

#define PASSENGERS 40
#define BAGGAGE  100

typedef struct {
    time_t arrival_time;
    int id;
    int baggage_count;
    int luggage_size;
} passenger_t;

typedef struct {
    int space;
} baggage_carousel_t;

pthread_t passengers[PASSENGERS];
pthread_mutex_t carousel_mutex = PTHREAD_MUTEX_INITIALIZER;
baggage_carousel_t carousel;

void* passenger(void *arg){
    passenger_t *p = (passenger_t*)arg;

    pthread_mutex_lock(&carousel_mutex);
    while(carousel.space < p->luggage_size){
        pthread_mutex_unlock(&carousel_mutex);
        sleep(1);
        pthread_mutex_lock(&carousel_mutex);
    }
    carousel.space -= p->luggage_size;
    printf("Passenger %d arrived at %d with %d bags, taking %d space on carousel.\n", p->id, p->arrival_time, p->baggage_count, p->luggage_size);
    sleep(p->luggage_size);
    carousel.space += p->luggage_size;
    pthread_mutex_unlock(&carousel_mutex);

    return NULL;
}

int main(void){

    carousel.space = BAGGAGE;

    int i;
    passenger_t p[PASSENGERS];
    srand(time(NULL));

    for(i = 0; i < PASSENGERS; i++){
        p[i].id = i;
        p[i].arrival_time = rand() % 120 + 1;
        p[i].baggage_count = rand() % 5 + 1;
        p[i].luggage_size = p[i].baggage_count * 5;
        pthread_create(&passengers[i], NULL, passenger, &p[i]);
    }

    for(i = 0; i < PASSENGERS; i++){
        pthread_join(passengers[i], NULL);
    }

    return 0;
}