//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/wait.h>

#define SHM_SIZE 1024
#define SEM_KEY 1234

int main() {
    // Create shared memory
    int shm_id = shmget(IPC_PRIVATE, SHM_SIZE, IPC_CREAT | 0666);
    if (shm_id == -1) {
        perror("shmget");
        return EXIT_FAILURE;
    }

    // Attach shared memory to our process
    void *shm_addr = shmat(shm_id, NULL, 0);
    if (shm_addr == (void *)-1) {
        perror("shmat");
        return EXIT_FAILURE;
    }

    // Create semaphore
    int sem_id = semget(SEM_KEY, 1, IPC_CREAT | 0666);
    if (sem_id == -1) {
        perror("semget");
        return EXIT_FAILURE;
    }

    // Initialize semaphore to 1
    if (semctl(sem_id, 0, SETVAL, 1) == -1) {
        perror("semctl");
        return EXIT_FAILURE;
    }

    // Create child process
    pid_t child_pid = fork();
    if (child_pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }

    if (child_pid == 0) {
        // Child process
        while (1) {
            // Wait for semaphore
            if (semop(sem_id, &(struct sembuf){0, -1, 0}, 1) == -1) {
                perror("semop");
                return EXIT_FAILURE;
            }

            // Read from shared memory
            char *message = (char *)shm_addr;
            printf("Child: %s\n", message);

            // Release semaphore
            if (semop(sem_id, &(struct sembuf){0, 1, 0}, 1) == -1) {
                perror("semop");
                return EXIT_FAILURE;
            }

            // Sleep for 1 second
            sleep(1);
        }
    } else {
        // Parent process
        while (1) {
            // Write to shared memory
            char *message = (char *)shm_addr;
            sprintf(message, "Hello from parent");

            // Signal semaphore
            if (semop(sem_id, &(struct sembuf){0, 1, 0}, 1) == -1) {
                perror("semop");
                return EXIT_FAILURE;
            }

            // Sleep for 1 second
            sleep(1);
        }
    }

    // Wait for child process to exit
    wait(NULL);

    // Detach shared memory
    if (shmdt(shm_addr) == -1) {
        perror("shmdt");
        return EXIT_FAILURE;
    }

    // Destroy shared memory
    if (shmctl(shm_id, IPC_RMID, NULL) == -1) {
        perror("shmctl");
        return EXIT_FAILURE;
    }

    // Destroy semaphore
    if (semctl(sem_id, 0, IPC_RMID, NULL) == -1) {
        perror("semctl");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}