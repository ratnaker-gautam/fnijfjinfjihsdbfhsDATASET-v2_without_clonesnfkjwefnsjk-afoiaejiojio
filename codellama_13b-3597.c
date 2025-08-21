//Code Llama-13B DATASET v1.0 Category: Interprocess communication ; Style: ephemeral
/*
 * A unique C interprocess communication example program in an ephemeral style.
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <time.h>

#define SHM_SIZE 4096
#define SEM_NAME "/my_sem"
#define SHM_NAME "/my_shm"

int main() {
    // Create a shared memory segment
    int shm_id = shmget(SHM_NAME, SHM_SIZE, IPC_CREAT | 0666);
    if (shm_id == -1) {
        perror("shmget");
        exit(1);
    }

    // Create a semaphore
    int sem_id = semget(SEM_NAME, 1, IPC_CREAT | 0666);
    if (sem_id == -1) {
        perror("semget");
        exit(1);
    }

    // Fork a child process
    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        // Attach to the shared memory segment
        char *shm_addr = shmat(shm_id, NULL, 0);
        if (shm_addr == (char *)-1) {
            perror("shmat");
            exit(1);
        }

        // Attach to the semaphore
        struct sembuf sb = {0, 1, 0};
        if (semop(sem_id, &sb, 1) == -1) {
            perror("semop");
            exit(1);
        }

        // Update the shared memory
        sprintf(shm_addr, "Child process: %d", (int)time(NULL));

        // Detach from the shared memory segment
        if (shmdt(shm_addr) == -1) {
            perror("shmdt");
            exit(1);
        }

        // Detach from the semaphore
        if (semctl(sem_id, 0, IPC_RMID) == -1) {
            perror("semctl");
            exit(1);
        }

        // Exit the child process
        exit(0);
    } else if (pid > 0) {
        // Parent process
        // Attach to the shared memory segment
        char *shm_addr = shmat(shm_id, NULL, 0);
        if (shm_addr == (char *)-1) {
            perror("shmat");
            exit(1);
        }

        // Attach to the semaphore
        struct sembuf sb = {0, 1, 0};
        if (semop(sem_id, &sb, 1) == -1) {
            perror("semop");
            exit(1);
        }

        // Update the shared memory
        sprintf(shm_addr, "Parent process: %d", (int)time(NULL));

        // Detach from the shared memory segment
        if (shmdt(shm_addr) == -1) {
            perror("shmdt");
            exit(1);
        }

        // Detach from the semaphore
        if (semctl(sem_id, 0, IPC_RMID) == -1) {
            perror("semctl");
            exit(1);
        }

        // Wait for the child process to exit
        wait(NULL);

        // Print the updated shared memory
        printf("Shared memory: %s\n", shm_addr);

        // Exit the parent process
        exit(0);
    } else {
        // Error creating the child process
        perror("fork");
        exit(1);
    }

    return 0;
}