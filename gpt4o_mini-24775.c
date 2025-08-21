//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <sys/sem.h>
#include <pthread.h>
#include <semaphore.h>
#include <fcntl.h>

#define SIZE 10 // Buffer size
#define BUFFER_KEY 12345 // Key for shared memory
#define SEMAPHORE_KEY 67890 // Key for semaphores

int *buffer; // Shared buffer
int in = 0; // Next empty slot in the buffer
int out = 0; // Next full slot in the buffer

sem_t *empty; // Semaphore for empty slots
sem_t *full; // Semaphore for full slots

void *producer(void *arg) {
    for (int i = 0; i < 20; i++) {
        sem_wait(empty); // Wait for empty slot

        // Produce an item
        buffer[in] = i;
        printf("Produced: %d\n", buffer[in]);

        in = (in + 1) % SIZE; // Move to the next slot

        sem_post(full); // Signal that an item is produced
        sleep(rand() % 2); // Simulate variable production time
    }
    return NULL;
}

void *consumer(void *arg) {
    for (int i = 0; i < 20; i++) {
        sem_wait(full); // Wait for a full slot

        // Consume an item
        int item = buffer[out];
        printf("Consumed: %d\n", item);

        out = (out + 1) % SIZE; // Move to the next slot

        sem_post(empty); // Signal that an item is consumed
        sleep(rand() % 2); // Simulate variable consumption time
    }
    return NULL;
}

int main() {
    // Create shared memory segment
    int shm_id = shmget(BUFFER_KEY, SIZE * sizeof(int), IPC_CREAT | 0666);
    if (shm_id < 0) {
        perror("shmget failed");
        return 1;
    }

    // Attach shared memory
    buffer = (int *)shmat(shm_id, NULL, 0);
    if (buffer == (int *)-1) {
        perror("shmat failed");
        return 1;
    }

    // Initialize semaphores
    empty = sem_open("/empty", O_CREAT, 0644, SIZE);
    full = sem_open("/full", O_CREAT, 0644, 0);
    if (empty == SEM_FAILED || full == SEM_FAILED) {
        perror("sem_open failed");
        return 1;
    }

    pthread_t prod_tid, cons_tid;

    // Create producer and consumer threads
    pthread_create(&prod_tid, NULL, producer, NULL);
    pthread_create(&cons_tid, NULL, consumer, NULL);

    // Wait for threads to finish
    pthread_join(prod_tid, NULL);
    pthread_join(cons_tid, NULL);

    // Clean up
    shmdt(buffer);
    shmctl(shm_id, IPC_RMID, NULL);
    sem_close(empty);
    sem_close(full);
    sem_unlink("/empty");
    sem_unlink("/full");

    return 0;
}