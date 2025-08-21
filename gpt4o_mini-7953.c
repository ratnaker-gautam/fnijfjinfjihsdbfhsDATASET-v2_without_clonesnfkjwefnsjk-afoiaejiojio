//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>

#define MAX_TEMP 100
#define MIN_TEMP 0
#define TEMP_UPDATE_INTERVAL 1

pthread_mutex_t temp_mutex;
float current_temperature = 0.0;
bool running = true;

void* generate_temperature(void* args) {
    srand(time(NULL));
    while (running) {
        pthread_mutex_lock(&temp_mutex);
        current_temperature = ((float)rand() / RAND_MAX) * (MAX_TEMP - MIN_TEMP) + MIN_TEMP;
        pthread_mutex_unlock(&temp_mutex);
        sleep(TEMP_UPDATE_INTERVAL);
    }
    return NULL;
}

void display_temperature() {
    while (running) {
        usleep(500000); // Update display every 500 milliseconds
        pthread_mutex_lock(&temp_mutex);
        printf("\rCurrent Temperature: %.2f C    ", current_temperature);
        fflush(stdout);
        pthread_mutex_unlock(&temp_mutex);
    }
}

void cleanup() {
    pthread_mutex_destroy(&temp_mutex);
    running = false;
}

int main() {
    pthread_t temp_thread;
    pthread_mutex_init(&temp_mutex, NULL);

    if (pthread_create(&temp_thread, NULL, generate_temperature, NULL) != 0) {
        fprintf(stderr, "Error creating thread\n");
        return 1;
    }

    printf("Temperature Monitor\n");
    printf("-------------------\n");
  
    // Display temperature until user interrupts
    display_temperature();

    // Cleanup and exit
    cleanup();
    pthread_join(temp_thread, NULL);
    
    printf("\nTemperature Monitoring Stopped\n");
    return 0;
}