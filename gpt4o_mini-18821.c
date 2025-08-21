//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <semaphore.h>
#include <fcntl.h>
#include <time.h>

#define SHM_SIZE 1024     // Size of shared memory
#define MAX_ITEMS 10      // Maximum items producer can produce

// Shared memory structure
struct shared_data {
    int buffer[MAX_ITEMS]; // Circular buffer
    int in;                // Index for producer
    int out;               // Index for consumer
};

// Function to generate a random number
int get_random_number() {
    return rand() % 100;
}

// Producer function
void producer(sem_t *empty, sem_t *full, struct shared_data *data) {
    for (int i = 0; i < MAX_ITEMS; ++i) {
        sem_wait(empty); // Wait for empty slot

        // Produce an item
        int item = get_random_number();
        data->buffer[data->in] = item;
        printf("Produced: %d\n", item);
        data->in = (data->in + 1) % MAX_ITEMS;

        sem_post(full); // Signal that there is a new item
        sleep(1);       // Simulate time taken to produce an item
    }
}

// Consumer function
void consumer(sem_t *full, sem_t *empty, struct shared_data *data) {
    for (int i = 0; i < MAX_ITEMS; ++i) {
        sem_wait(full); // Wait for available item

        // Consume an item
        int item = data->buffer[data->out];
        printf("Consumed: %d\n", item);
        data->out = (data->out + 1) % MAX_ITEMS;

        sem_post(empty); // Signal that there is an empty slot
        sleep(1);        // Simulate time taken to consume an item
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    // Allocate shared memory
    int shm_fd = shmget(IPC_PRIVATE, sizeof(struct shared_data), IPC_CREAT | 0666);
    struct shared_data *data = (struct shared_data *)shmat(shm_fd, NULL, 0);

    // Initialize shared data
    data->in = 0;
    data->out = 0;

    // Initialize semaphores
    sem_t *empty = sem_open("/empty", O_CREAT, 0644, MAX_ITEMS);
    sem_t *full = sem_open("/full", O_CREAT, 0644, 0);

    if (empty == SEM_FAILED || full == SEM_FAILED) {
        perror("sem_open failed");
        return 1;
    }

    // Fork the process
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        return 1;
    }

    if (pid == 0) { // Child process (Consumer)
        consumer(full, empty, data);
        shmdt(data); // Detach shared memory
    } else { // Parent process (Producer)
        producer(empty, full, data);
        wait(NULL); // Wait for child process to finish
        shmdt(data); // Detach shared memory

        // Clean up semaphores
        sem_unlink("/empty");
        sem_unlink("/full");
    }

    // Cleanup shared memory
    shmctl(shm_fd, IPC_RMID, NULL);

    return 0;
}