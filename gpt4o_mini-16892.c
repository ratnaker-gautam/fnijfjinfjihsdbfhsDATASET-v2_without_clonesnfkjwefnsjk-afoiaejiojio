//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_INTERSECTIONS 3
#define GREEN_DURATION 5
#define YELLOW_DURATION 2
#define RED_DURATION 5

typedef enum { RED, GREEN, YELLOW } TrafficLightState;

typedef struct {
    int id;
    TrafficLightState state;
    pthread_mutex_t lock;
    pthread_cond_t cond;
} Intersection;

void* traffic_light_controller(void* arg) {
    Intersection* intersection = (Intersection*)arg;

    while (1) {
        // GREEN light duration
        pthread_mutex_lock(&intersection->lock);
        intersection->state = GREEN;
        printf("Intersection %d: GREEN light ON for %d seconds\n", intersection->id, GREEN_DURATION);
        pthread_cond_broadcast(&intersection->cond);
        pthread_mutex_unlock(&intersection->lock);
        sleep(GREEN_DURATION);

        // YELLOW light duration
        pthread_mutex_lock(&intersection->lock);
        intersection->state = YELLOW;
        printf("Intersection %d: YELLOW light ON for %d seconds\n", intersection->id, YELLOW_DURATION);
        pthread_cond_broadcast(&intersection->cond);
        pthread_mutex_unlock(&intersection->lock);
        sleep(YELLOW_DURATION);

        // RED light duration
        pthread_mutex_lock(&intersection->lock);
        intersection->state = RED;
        printf("Intersection %d: RED light ON for %d seconds\n", intersection->id, RED_DURATION);
        pthread_cond_broadcast(&intersection->cond);
        pthread_mutex_unlock(&intersection->lock);
        sleep(RED_DURATION);
    }
}

void* pedestrian_sign_controller(void* arg) {
    Intersection* intersection = (Intersection*)arg;
    int wait_time;

    while (1) {
        pthread_mutex_lock(&intersection->lock);
        while (intersection->state == GREEN) {
            pthread_cond_wait(&intersection->cond, &intersection->lock);
        }
        pthread_mutex_unlock(&intersection->lock);
        
        wait_time = intersection->state == RED ? 3 : 1;
        printf("Intersection %d: Pedestrian signal ON for %d seconds\n", intersection->id, wait_time);
        sleep(wait_time);
    }
}

int main() {
    pthread_t traffic_light_threads[NUM_INTERSECTIONS];
    pthread_t pedestrian_threads[NUM_INTERSECTIONS];
    Intersection intersections[NUM_INTERSECTIONS];

    // Initialize intersections
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        intersections[i].id = i + 1;
        intersections[i].state = RED;
        pthread_mutex_init(&intersections[i].lock, NULL);
        pthread_cond_init(&intersections[i].cond, NULL);
        pthread_create(&traffic_light_threads[i], NULL, traffic_light_controller, &intersections[i]);
        pthread_create(&pedestrian_threads[i], NULL, pedestrian_sign_controller, &intersections[i]);
    }

    // Join threads (in an actual application, you might not want to join here)
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        pthread_join(traffic_light_threads[i], NULL);
        pthread_join(pedestrian_threads[i], NULL);
    }

    // Cleanup
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        pthread_mutex_destroy(&intersections[i].lock);
        pthread_cond_destroy(&intersections[i].cond);
    }

    return 0;
}