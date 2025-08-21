//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

#define NUM_COMPONENTS 5

typedef struct {
    char type;
    double value;
    double result;
} Component;

Component components[NUM_COMPONENTS];
pthread_mutex_t mutex;

void* process_component(void* arg) {
    int index = *(int*)arg;

    switch (components[index].type) {
        case 'R': // Resistor
            components[index].result = components[index].value;
            printf("Resistor (R): %lf Ohms\n", components[index].result);
            break;
        case 'C': // Capacitor
            components[index].result = 1 / (components[index].value); // Impedance
            printf("Capacitor (C): %lf F\n", components[index].result);
            break;
        case 'L': // Inductor
            components[index].result = components[index].value; // Reactance
            printf("Inductor (L): %lf H\n", components[index].result);
            break;
        default:
            printf("Unknown Component Type\n");
            components[index].result = 0;
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_COMPONENTS];
    int indices[NUM_COMPONENTS];

    // Initialize components
    components[0] = (Component){'R', 10.0, 0};
    components[1] = (Component){'C', 5.0, 0};
    components[2] = (Component){'L', 3.0, 0};
    components[3] = (Component){'R', 100.0, 0};
    components[4] = (Component){'C', 0.1, 0};

    // Create threads to process each component
    for (int i = 0; i < NUM_COMPONENTS; i++) {
        indices[i] = i;
        if (pthread_create(&threads[i], NULL, process_component, &indices[i]) != 0) {
            fprintf(stderr, "Error creating thread for component %d\n", i);
            return 1;
        }
    }

    // Wait for threads to complete
    for (int i = 0; i < NUM_COMPONENTS; i++) {
        pthread_join(threads[i], NULL);
    }

    double total_impedance = 0;
    for (int i = 0; i < NUM_COMPONENTS; i++) {
        total_impedance += components[i].result;
    }

    printf("Total Impedance of the Circuit: %lf\n", total_impedance);

    return 0;
}