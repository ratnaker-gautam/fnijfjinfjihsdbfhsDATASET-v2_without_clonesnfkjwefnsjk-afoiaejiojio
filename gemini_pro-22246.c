//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>

// Create a semaphore set with the given number of semaphores
int createSemaphoreSet(int numSemaphores) {
    key_t key = ftok(".", 'S');
    int semid = semget(key, numSemaphores, IPC_CREAT | 0666);
    if (semid == -1) {
        perror("semget");
        exit(EXIT_FAILURE);
    }
    return semid;
}

// Initialize a semaphore in the given semaphore set to the given value
void initializeSemaphore(int semid, int semnum, int value) {
    union semun {
        int val;
        struct semid_ds *buf;
        unsigned short *array;
    } arg;
    arg.val = value;
    if (semctl(semid, semnum, SETVAL, arg) == -1) {
        perror("semctl");
        exit(EXIT_FAILURE);
    }
}

// Perform a synchronous wait operation on the given semaphore
void waitSemaphore(int semid, int semnum) {
    struct sembuf op = {semnum, -1, 0};
    if (semop(semid, &op, 1) == -1) {
        perror("semop");
        exit(EXIT_FAILURE);
    }
}

// Perform a synchronous signal operation on the given semaphore
void signalSemaphore(int semid, int semnum) {
    struct sembuf op = {semnum, 1, 0};
    if (semop(semid, &op, 1) == -1) {
        perror("semop");
        exit(EXIT_FAILURE);
    }
}

// Delete the given semaphore set
void deleteSemaphoreSet(int semid) {
    if (semctl(semid, 0, IPC_RMID) == -1) {
        perror("semctl");
        exit(EXIT_FAILURE);
    }
}

int main() {
    // Create a semaphore set with two semaphores
    int semid = createSemaphoreSet(2);

    // Initialize the first semaphore to 1
    initializeSemaphore(semid, 0, 1);

    // Initialize the second semaphore to 0
    initializeSemaphore(semid, 1, 0);

    // Create two child processes
    pid_t pid1 = fork();
    if (pid1 == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid1 == 0) {
        // Child process 1
        while (1) {
            // Wait for the first semaphore
            waitSemaphore(semid, 0);

            // Print a message
            printf("Child process 1 is running\n");

            // Signal the second semaphore
            signalSemaphore(semid, 1);
        }
    } else {
        // Parent process
        pid_t pid2 = fork();
        if (pid2 == -1) {
            perror("fork");
            exit(EXIT_FAILURE);
        }

        if (pid2 == 0) {
            // Child process 2
            while (1) {
                // Wait for the second semaphore
                waitSemaphore(semid, 1);

                // Print a message
                printf("Child process 2 is running\n");

                // Signal the first semaphore
                signalSemaphore(semid, 0);
            }
        } else {
            // Wait for both child processes to terminate
            wait(NULL);
            wait(NULL);

            // Delete the semaphore set
            deleteSemaphoreSet(semid);
        }
    }

    return EXIT_SUCCESS;
}