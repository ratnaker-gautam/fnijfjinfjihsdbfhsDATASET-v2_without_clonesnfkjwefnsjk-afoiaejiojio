//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <semaphore.h>

#define SHM_SIZE 1024   // Size of shared memory
#define SEMAPHORE_NAME "/my_semaphore"
#define SHM_KEY 1234    // Key for shared memory

// Function to write messages to shared memory
void write_to_shared_memory(char *shm_addr) {
    for (int i = 0; i < 5; i++) {
        sprintf(shm_addr, "Message %d from Writer Process\n", i + 1);
        printf("Writer Process: Wrote '%s'", shm_addr);
        sleep(1); // Simulate some delay
    }
}

// Function to read messages from shared memory
void read_from_shared_memory(char *shm_addr) {
    for (int i = 0; i < 5; i++) {
        printf("Reader Process: Read '%s'", shm_addr);
        sleep(2); // Simulate some delay
    }
}

int main() {
    int shm_id;
    char *shm_addr;
    sem_t *sem;

    // Create shared memory
    shm_id = shmget(SHM_KEY, SHM_SIZE, IPC_CREAT | 0666);
    if (shm_id < 0) {
        perror("shmget");
        exit(1);
    }

    // Attach shared memory
    shm_addr = (char *)shmat(shm_id, NULL, 0);
    if (shm_addr == (char *) -1) {
        perror("shmat");
        exit(1);
    }

    // Create a semaphore for synchronization
    sem = sem_open(SEMAPHORE_NAME, O_CREAT, 0644, 1);
    if (sem == SEM_FAILED) {
        perror("sem_open");
        exit(1);
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        exit(1);
    }

    // Writer process
    if (pid == 0) {
        for (int i = 0; i < 5; i++) {
            sem_wait(sem); // Wait for semaphore
            write_to_shared_memory(shm_addr);
            sem_post(sem); // Signal the semaphore
        }
        exit(0);
    } else { // Parent process acts as reader
        for (int i = 0; i < 5; i++) {
            sem_wait(sem); // Wait for semaphore
            read_from_shared_memory(shm_addr);
            sem_post(sem); // Signal the semaphore
        }
        wait(NULL); // Wait for writer process to finish

        // Clean up shared memory and semaphore
        if (shmdt(shm_addr) == -1) {
            perror("shmdt");
            exit(1);
        }
        shmctl(shm_id, IPC_RMID, NULL);  // Destroy shared memory
        sem_close(sem);
        sem_unlink(SEMAPHORE_NAME);  // Remove the semaphore
    }

    return 0;
}