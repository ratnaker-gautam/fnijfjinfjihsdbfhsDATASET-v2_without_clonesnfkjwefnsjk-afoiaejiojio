//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <semaphore.h>
#include <fcntl.h>
#include <string.h>
#include <time.h>

#define SHM_SIZE 10  // size of the shared memory
#define MAX_NUM 100  // maximum random number
#define SEM_PRODUCER "/sem_producer"
#define SEM_CONSUMER "/sem_consumer"

// Structure to hold the shared memory data
typedef struct {
    int buffer[SHM_SIZE];  // shared buffer
    int count;             // number of items in buffer
} shared_data;

void producer(shared_data* data, sem_t* sem_producer, sem_t* sem_consumer) {
    while (1) {
        int num = rand() % MAX_NUM;  // generate a random number

        // Wait for empty slot in buffer
        sem_wait(sem_producer);
        
        // Critical section
        data->buffer[data->count] = num;
        data->count++;
        printf("Produced: %d\n", num);

        // Signal the consumer that there's data
        sem_post(sem_consumer);

        sleep(1); // Simulate processing time
    }
}

void consumer(shared_data* data, sem_t* sem_producer, sem_t* sem_consumer) {
    while (1) {
        // Wait for data in buffer
        sem_wait(sem_consumer);
        
        // Critical section
        data->count--;
        int num = data->buffer[data->count];
        printf("Consumed: %d\n", num);

        // Signal producer that there's space in buffer
        sem_post(sem_producer);

        sleep(3); // Simulate processing time
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    // Create shared memory
    int shm_id = shmget(IPC_PRIVATE, sizeof(shared_data), IPC_CREAT | 0666);
    if (shm_id < 0) {
        perror("shmget failed");
        exit(1);
    }

    // Attach shared memory
    shared_data* data = (shared_data*)shmat(shm_id, NULL, 0);
    if (data == (shared_data*)-1) {
        perror("shmat failed");
        exit(1);
    }

    // Initialize shared data
    memset(data, 0, sizeof(shared_data));

    // Create semaphores
    sem_t* sem_producer = sem_open(SEM_PRODUCER, O_CREAT, 0644, SHM_SIZE); // For producer
    sem_t* sem_consumer = sem_open(SEM_CONSUMER, O_CREAT, 0644, 0); // For consumer

    if (sem_producer == SEM_FAILED || sem_consumer == SEM_FAILED) {
        perror("sem_open failed");
        exit(1);
    }

    // Fork processes
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }

    if (pid == 0) {
        // Child process - Consumer
        consumer(data, sem_producer, sem_consumer);
    } else {
        // Parent process - Producer
        producer(data, sem_producer, sem_consumer);

        // Wait for child process to finish (though it won't in this example)
        wait(NULL);

        // Clean up shared memory and semaphores
        shmdt(data);
        shmctl(shm_id, IPC_RMID, NULL);
        sem_close(sem_producer);
        sem_close(sem_consumer);
        sem_unlink(SEM_PRODUCER);
        sem_unlink(SEM_CONSUMER);
    }

    return 0;
}