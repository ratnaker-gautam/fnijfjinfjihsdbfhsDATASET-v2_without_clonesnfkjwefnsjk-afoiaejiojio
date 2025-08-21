//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <semaphore.h>
#include <fcntl.h>
#include <string.h>

#define SHM_SIZE 1024
#define MAX_NUMBERS 10

typedef struct {
    int numbers[MAX_NUMBERS];
    int count;
} shared_data;

// Function to initialize semaphore
sem_t* init_semaphore(const char *name, int initial_value) {
    sem_unlink(name); // Remove any previous semaphore
    sem_t *sem = sem_open(name, O_CREAT, 0644, initial_value);
    if (sem == SEM_FAILED) {
        perror("sem_open failed");
        exit(EXIT_FAILURE);
    }
    return sem;
}

// Producer function
void producer(shared_data *data, sem_t *empty, sem_t *full) {
    for (int i = 0; i < MAX_NUMBERS; i++) {
        sem_wait(empty); // Wait for empty slot
        data->numbers[data->count] = rand() % 100; // Generate a random number
        printf("Producer produced: %d\n", data->numbers[data->count]);
        data->count++;
        sem_post(full); // Signal that new item is available
        sleep(1); // Simulate time taken to produce
    }
}

// Consumer function
void consumer(shared_data *data, sem_t *empty, sem_t *full) {
    for (int i = 0; i < MAX_NUMBERS; i++) {
        sem_wait(full); // Wait for full slot
        data->count--;
        printf("Consumer consumed: %d\n", data->numbers[data->count]);
        sem_post(empty); // Signal that slot is empty
        sleep(1); // Simulate time taken to consume
    }
}

// Main program
int main() {
    int shm_id;
    shared_data *data;
    const char *sem_empty_name = "/sem_empty";
    const char *sem_full_name = "/sem_full";

    // Create shared memory
    shm_id = shmget(IPC_PRIVATE, sizeof(shared_data), IPC_CREAT | 0666);
    if (shm_id < 0) {
        perror("shmget failed");
        exit(EXIT_FAILURE);
    }

    // Attach to shared memory
    data = (shared_data *)shmat(shm_id, NULL, 0);
    if (data == (shared_data *)-1) {
        perror("shmat failed");
        exit(EXIT_FAILURE);
    }

    // Initialize shared data
    data->count = 0;

    // Initialize semaphores
    sem_t *empty = init_semaphore(sem_empty_name, MAX_NUMBERS);
    sem_t *full = init_semaphore(sem_full_name, 0);

    // Create producer and consumer processes
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) { // Child process - Consumer
        consumer(data, empty, full);
        exit(0);
    } else { // Parent process - Producer
        producer(data, empty, full);
        wait(NULL); // Wait for child process to finish
    }

    // Cleanup
    shmdt(data);
    shmctl(shm_id, IPC_RMID, NULL);
    sem_close(empty);
    sem_close(full);
    sem_unlink(sem_empty_name);
    sem_unlink(sem_full_name);

    return 0;
}