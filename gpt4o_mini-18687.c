//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_ANIMALS 5
#define RACE_DISTANCE 100  // Distance each animal has to run

// Define a structure to hold the animal's data
typedef struct {
    char name[20];
    int speed;           // Speed of the animal (units per second)
    int distance;        // Distance covered by the animal
} Animal;

// Global array of animals
Animal animals[NUM_ANIMALS];
pthread_mutex_t mutex;

// Function to simulate the running of the animals
void* run_race(void* arg) {
    Animal* animal = (Animal*)arg;
    
    while(animal->distance < RACE_DISTANCE) {
        pthread_mutex_lock(&mutex);
        animal->distance += animal->speed;
        if (animal->distance > RACE_DISTANCE) {
            animal->distance = RACE_DISTANCE;  // Do not overshoot
        }
        printf("%s is at distance %d\n", animal->name, animal->distance);
        pthread_mutex_unlock(&mutex);
        sleep(1);  // Simulate time passing
    }
    
    printf("%s finished the race!\n", animal->name);
    return NULL;
}

int main() {
    // Seed random number generator
    srand(time(NULL));
    
    // Initialize the animals
    snprintf(animals[0].name, sizeof(animals[0].name), "Cheetah");
    animals[0].speed = rand() % 5 + 5;  // Speed between 5 and 10
    
    snprintf(animals[1].name, sizeof(animals[1].name), "Tortoise");
    animals[1].speed = rand() % 3 + 1;  // Speed between 1 and 3
    
    snprintf(animals[2].name, sizeof(animals[2].name), "Horse");
    animals[2].speed = rand() % 4 + 3;  // Speed between 3 and 6
    
    snprintf(animals[3].name, sizeof(animals[3].name), "Dog");
    animals[3].speed = rand() % 3 + 2;  // Speed between 2 and 5
    
    snprintf(animals[4].name, sizeof(animals[4].name), "Rabbit");
    animals[4].speed = rand() % 6 + 4;  // Speed between 4 and 10
    
    // Initialize mutex
    pthread_mutex_init(&mutex, NULL);
    
    // Create threads for each animal
    pthread_t threads[NUM_ANIMALS];
    
    for (int i = 0; i < NUM_ANIMALS; i++) {
        animals[i].distance = 0;  // Initialize distance
        if (pthread_create(&threads[i], NULL, run_race, &animals[i]) != 0) {
            fprintf(stderr, "Error creating thread for %s\n", animals[i].name);
            return 1;
        }
    }
    
    // Wait for all threads to finish
    for (int i = 0; i < NUM_ANIMALS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    // Cleanup mutex
    pthread_mutex_destroy(&mutex);
    
    printf("All animals have finished the race!\n");
    
    return 0;
}