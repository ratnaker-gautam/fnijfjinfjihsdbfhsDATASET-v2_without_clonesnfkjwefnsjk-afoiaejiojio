//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <semaphore.h>
#include <string.h>
#include <signal.h>

#define SHM_NAME "/my_shm"
#define SEM_EMPTY "/sem_empty"
#define SEM_FULL "/sem_full"
#define BUFFER_SIZE 10

int *buffer;
int *count;

// Signal handler to clean up before exit
void cleanup() {
    shm_unlink(SHM_NAME);
    sem_unlink(SEM_EMPTY);
    sem_unlink(SEM_FULL);
    exit(0);
}

int main() {
    signal(SIGINT, cleanup);
    
    // Create a shared memory segment
    int shm_fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    ftruncate(shm_fd, sizeof(int) * (BUFFER_SIZE + 1)); // count is an integer
    buffer = mmap(0, sizeof(int) * (BUFFER_SIZE + 1), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    count = buffer + BUFFER_SIZE; // Last integer to keep track of count

    *count = 0; // Initialize count

    // Create semaphores
    sem_t *sem_empty = sem_open(SEM_EMPTY, O_CREAT, 0666, BUFFER_SIZE);
    sem_t *sem_full = sem_open(SEM_FULL, O_CREAT, 0666, 0);

    if (sem_empty == SEM_FAILED || sem_full == SEM_FAILED) {
        perror("sem_open failed");
        return 1;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        cleanup();
    }

    if (pid == 0) { // Child process (Producer)
        srand(getpid());
        for (int i = 0; i < 20; i++) {
            sem_wait(sem_empty);
            buffer[*count] = rand() % 100; // Produce a random number
            printf("Produced: %d\n", buffer[*count]);
            (*count)++;
            sem_post(sem_full);
            sleep(1); // Simulate time taken to produce
        }
    } else { // Parent process (Consumer)
        for (int i = 0; i < 20; i++) {
            sem_wait(sem_full);
            (*count)--;
            printf("Consumed: %d\n", buffer[*count]);
            sem_post(sem_empty);
            sleep(1); // Simulate time taken to consume
        }
        wait(NULL); // Wait for the child to finish
    }

    // Cleanup
    cleanup();
    return 0;
}