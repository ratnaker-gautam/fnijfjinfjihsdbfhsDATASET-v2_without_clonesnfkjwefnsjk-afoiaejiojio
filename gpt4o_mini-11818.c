//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <semaphore.h>
#include <errno.h>

#define SHM_NAME "/my_shm"
#define SEM_FULL "/sem_full"
#define SEM_EMPTY "/sem_empty"
#define MAX_SIZE 10

typedef struct {
    int buffer[MAX_SIZE];
    int count;
} shared_data;

void producer(shared_data *data, sem_t *sem_full, sem_t *sem_empty) {
    for (int i = 0; i < 20; i++) {
        // Produce an item
        sem_wait(sem_empty); // Wait if the buffer is full
        data->buffer[data->count++] = i; // Add item to buffer
        printf("Producer produced: %d\n", i);
        sem_post(sem_full); // Signal that the buffer is not empty
        sleep(rand() % 2); // Simulate variable production time
    }
}

void consumer(shared_data *data, sem_t *sem_full, sem_t *sem_empty) {
    for (int i = 0; i < 20; i++) {
        // Consume an item
        sem_wait(sem_full); // Wait if the buffer is empty
        int item = data->buffer[--data->count]; // Remove item from buffer
        printf("Consumer consumed: %d\n", item);
        sem_post(sem_empty); // Signal that the buffer is not full
        sleep(rand() % 3); // Simulate variable consumption time
    }
}

int main() {
    srand(time(NULL)); // Seed for randomness

    // Create shared memory segment
    int shm_fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    ftruncate(shm_fd, sizeof(shared_data)); // Set size of shared memory
    shared_data *data = mmap(NULL, sizeof(shared_data), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    data->count = 0; // Initialize count to 0

    // Create semaphores
    sem_t *sem_full = sem_open(SEM_FULL, O_CREAT, 0666, 0);
    sem_t *sem_empty = sem_open(SEM_EMPTY, O_CREAT, 0666, MAX_SIZE);

    if (sem_full == SEM_FAILED || sem_empty == SEM_FAILED) {
        perror("sem_open failed");
        exit(1);
    }

    // Create producer and consumer processes
    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    }

    if (pid == 0) {
        // Child process (Consumer)
        consumer(data, sem_full, sem_empty);
    } else {
        // Parent process (Producer)
        producer(data, sem_full, sem_empty);
        wait(NULL); // Wait for the child process to finish
    }

    // Clean up
    munmap(data, sizeof(shared_data));
    shm_unlink(SHM_NAME);
    sem_close(sem_full);
    sem_close(sem_empty);
    sem_unlink(SEM_FULL);
    sem_unlink(SEM_EMPTY);

    return 0;
}