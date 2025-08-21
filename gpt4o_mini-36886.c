//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

#define NUM_CARS 20
#define RED_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 5

typedef struct {
    int id;
    int passed;
} Car;

Car cars[NUM_CARS];
pthread_mutex_t traffic_mutex;
pthread_cond_t traffic_cond;
int traffic_light; // 0 = red, 1 = green
int current_car_index = 0;

void* car_simulation(void* arg) {
    Car* car = (Car*)arg;
    
    while (!car->passed) {
        pthread_mutex_lock(&traffic_mutex);
        
        while (traffic_light == 0) {
            printf("Car %d is waiting at the red light...\n", car->id);
            pthread_cond_wait(&traffic_cond, &traffic_mutex);
        }
        
        printf("Car %d is passing through the intersection...\n", car->id);
        car->passed = 1;
        current_car_index++;
        
        pthread_mutex_unlock(&traffic_mutex);
        sleep(1);  // Simulate time taken to pass the intersection
    }
    
    return NULL;
}

void* traffic_light_control(void* arg) {
    while (current_car_index < NUM_CARS) {
        pthread_mutex_lock(&traffic_mutex);
        
        // Switch to green light
        traffic_light = 1;
        printf("Traffic light is GREEN! Cars can pass.\n");
        pthread_cond_broadcast(&traffic_cond);
        sleep(GREEN_LIGHT_DURATION);
        
        // Switch to red light
        traffic_light = 0;
        printf("Traffic light is RED! Cars must stop.\n");
        
        pthread_mutex_unlock(&traffic_mutex);
        sleep(RED_LIGHT_DURATION);
    }
    
    return NULL;
}

int main() {
    srand(time(0));
    pthread_t car_threads[NUM_CARS];
    pthread_t light_thread;
    
    // Initialize traffic light and mutex
    traffic_light = 0; // Start with red light
    pthread_mutex_init(&traffic_mutex, NULL);
    pthread_cond_init(&traffic_cond, NULL);
    
    // Create cars
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].passed = 0;
        pthread_create(&car_threads[i], NULL, car_simulation, (void*)&cars[i]);
    }
    
    // Create traffic light control thread
    pthread_create(&light_thread, NULL, traffic_light_control, NULL);
    
    // Join car threads
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(car_threads[i], NULL);
    }
    
    // Join traffic light control thread
    pthread_join(light_thread, NULL);
    
    // Clean up
    pthread_mutex_destroy(&traffic_mutex);
    pthread_cond_destroy(&traffic_cond);
    
    printf("All cars have passed through the intersection.\n");
    return 0;
}