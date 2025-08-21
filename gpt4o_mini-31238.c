//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_INTERFACES 5
#define SIGNAL_SAMPLE_INTERVAL 3

typedef struct {
    char interface_name[20];
    int strength;
} InterfaceSignal;

InterfaceSignal signals[NUM_INTERFACES];
pthread_mutex_t mutex;

void* analyze_signal_strength(void* arg) {
    InterfaceSignal* iface_signal = (InterfaceSignal*)arg;
    while (1) {
        // Mock signal strength ranging from 0 to 100
        iface_signal->strength = rand() % 101;

        // Lock mutex before accessing shared data
        pthread_mutex_lock(&mutex);
        printf("Signal Strength on %s: %d\n", iface_signal->interface_name, iface_signal->strength);
        pthread_mutex_unlock(&mutex);

        sleep(SIGNAL_SAMPLE_INTERVAL);
    }
    return NULL;
}

void initialize_interfaces() {
    for (int i = 0; i < NUM_INTERFACES; i++) {
        snprintf(signals[i].interface_name, sizeof(signals[i].interface_name), "wlan%d", i);
        signals[i].strength = 0;
    }
}

int main() {
    srand(time(NULL));
    pthread_t threads[NUM_INTERFACES];

    // Initialize mutex
    if (pthread_mutex_init(&mutex, NULL) != 0) {
        fprintf(stderr, "Mutex initialization failed\n");
        return 1;
    }

    initialize_interfaces();

    // Create threads to analyze signal strength per interface
    for (int i = 0; i < NUM_INTERFACES; i++) {
        if (pthread_create(&threads[i], NULL, analyze_signal_strength, (void*)&signals[i]) != 0) {
            fprintf(stderr, "Error creating thread for %s\n", signals[i].interface_name);
            return 1;
        }
    }

    // Main thread monitors input to terminate the program
    printf("Press Enter to terminate...\n");
    getchar();

    // Clean up
    for (int i = 0; i < NUM_INTERFACES; i++) {
        pthread_cancel(threads[i]);
        pthread_join(threads[i], NULL);
    }
    
    pthread_mutex_destroy(&mutex);
    printf("Wi-Fi Signal Strength Analyzer terminated.\n");
    return 0;
}