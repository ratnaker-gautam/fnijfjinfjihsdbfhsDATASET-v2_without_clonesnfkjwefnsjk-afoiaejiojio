//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define MAX_BAGS 5

typedef struct {
    char id[10];
    char owner[50];
} Baggage;

typedef struct {
    Baggage bags[MAX_BAGS];
    int count;
    pthread_mutex_t lock;
    pthread_cond_t not_empty;
} BaggageCarousel;

BaggageCarousel carousel;

void initCarousel(BaggageCarousel *c) {
    c->count = 0;
    pthread_mutex_init(&c->lock, NULL);
    pthread_cond_init(&c->not_empty, NULL);
}

void addBaggage(BaggageCarousel *c, Baggage bag) {
    pthread_mutex_lock(&c->lock);
    while (c->count >= MAX_BAGS) {
        printf("Carousel full, waiting for a romantic reunion...\n");
        pthread_cond_wait(&c->not_empty, &c->lock);
    }
    c->bags[c->count++] = bag;
    printf("A bag from %s has entered the carousel... O what a sweetest sight!\n", bag.owner);
    pthread_mutex_unlock(&c->lock);
}

Baggage removeBaggage(BaggageCarousel *c) {
    pthread_mutex_lock(&c->lock);
    while (c->count <= 0) {
        printf("No bags are here... waiting for love to bring them back...\n");
        pthread_cond_wait(&c->not_empty, &c->lock);
    }
    Baggage bag = c->bags[--c->count];
    printf("A precious bag belonging to %s has left the carousel...\n", bag.owner);
    pthread_cond_signal(&c->not_empty);
    pthread_mutex_unlock(&c->lock);
    return bag;
}

void* baggageArriver(void* param) {
    char* owner = (char*)param;
    for(int i = 0; i < 3; i++) {
        Baggage bag;
        snprintf(bag.id, sizeof(bag.id), "BAG%d", i);
        snprintf(bag.owner, sizeof(bag.owner), "%s", owner);
        addBaggage(&carousel, bag);
        sleep(rand() % 3);
    }
    return NULL;
}

void* baggageCollector(void* param) {
    for(int i = 0; i < 5; i++) {
        removeBaggage(&carousel);
        sleep(rand() % 2);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    initCarousel(&carousel);
    
    pthread_t arrivals[2];
    pthread_t collector;
    
    // Two lovers arriving with their baggage
    pthread_create(&arrivals[0], NULL, baggageArriver, "Alice");
    pthread_create(&arrivals[1], NULL, baggageArriver, "Bob");
    
    sleep(1); // Let the lovers arrive a bit
    
    // Collector eagerly awaiting the bags
    pthread_create(&collector, NULL, baggageCollector, NULL);
    
    // Wait for all threads to finish
    for(int i = 0; i < 2; i++) {
        pthread_join(arrivals[i], NULL);
    }
    pthread_join(collector, NULL);
    
    printf("The carousel of love has finished its dance. All bags have been reunited with their owners.\n");
    
    // Clean up resources
    pthread_mutex_destroy(&carousel.lock);
    pthread_cond_destroy(&carousel.not_empty);
    
    return 0;
}