//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

#define BUFFER_SIZE 5
#define NUM_POTION_MAKERS 3
#define NUM_DELIVERY_ELVES 2
#define PRODUCE_CYCLES 10

// Circular buffer to hold potions
char *buffer[BUFFER_SIZE];
int in = 0, out = 0;
sem_t empty, full;
pthread_mutex_t mutex;

void *potion_maker(void *id) {
    int maker_id = *((int *)id);
    for (int i = 0; i < PRODUCE_CYCLES; i++) {
        // Craft a potion
        usleep(rand() % 100000); // Simulating potion crafting time
        char *potion = malloc(10 * sizeof(char));
        sprintf(potion, "Potion-%d", maker_id);
        
        sem_wait(&empty); // Wait for space in the buffer
        pthread_mutex_lock(&mutex); // Lock the buffer for exclusive access

        // Add potion to the buffer
        buffer[in] = potion;
        printf("Potion Maker %d produced: %s\n", maker_id, potion);
        in = (in + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&mutex); // Unlock the buffer
        sem_post(&full); // Signal that a potion has been added
    }
    pthread_exit(NULL);
}

void *delivery_elf(void *id) {
    int elf_id = *((int *)id);
    for (int i = 0; i < PRODUCE_CYCLES; i++) {
        sem_wait(&full); // Wait for a potion to consume
        pthread_mutex_lock(&mutex); // Lock the buffer for exclusive access

        // Take potion from the buffer
        char *potion = buffer[out];
        printf("Delivery Elf %d delivered: %s\n", elf_id, potion);
        out = (out + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&mutex); // Unlock the buffer
        sem_post(&empty); // Signal that a space is available
        
        // Simulate delivery time
        usleep(rand() % 150000); 
        free(potion); // Free the potion memory after delivery
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t makers[NUM_POTION_MAKERS], elves[NUM_DELIVERY_ELVES];
    int maker_ids[NUM_POTION_MAKERS], elf_ids[NUM_DELIVERY_ELVES];

    // Initialize the semaphore and mutex
    sem_init(&empty, 0, BUFFER_SIZE); // Buffer empty slots
    sem_init(&full, 0, 0); // Buffer filled potions
    pthread_mutex_init(&mutex, NULL);

    // Create potion maker threads
    for (int i = 0; i < NUM_POTION_MAKERS; i++) {
        maker_ids[i] = i + 1; // Give IDs starting from 1
        pthread_create(&makers[i], NULL, potion_maker, (void *)&maker_ids[i]);
    }

    // Create delivery elf threads
    for (int i = 0; i < NUM_DELIVERY_ELVES; i++) {
        elf_ids[i] = i + 1; // Give IDs starting from 1
        pthread_create(&elves[i], NULL, delivery_elf, (void *)&elf_ids[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_POTION_MAKERS; i++) {
        pthread_join(makers[i], NULL);
    }
    for (int i = 0; i < NUM_DELIVERY_ELVES; i++) {
        pthread_join(elves[i], NULL);
    }

    // Cleanup
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);

    printf("All potions have been made and delivered!\n");
    return 0;
}