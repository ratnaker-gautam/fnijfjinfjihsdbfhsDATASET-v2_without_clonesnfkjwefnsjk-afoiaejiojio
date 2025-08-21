//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <errno.h>

#define SEM_KEY 1234

int main() {
    // Create a semaphore set with 2 semaphores
    int semid = semget(SEM_KEY, 2, IPC_CREAT | IPC_EXCL | 0600);
    if (semid == -1) {
        perror("semget");
        exit(1);
    }

    // Initialize the semaphores
    int ret = semctl(semid, 0, SETVAL, 1);
    if (ret == -1) {
        perror("semctl");
        exit(1);
    }

    ret = semctl(semid, 1, SETVAL, 0);
    if (ret == -1) {
        perror("semctl");
        exit(1);
    }

    // Create a child process
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(1);
    }

    // Parent process
    if (pid > 0) {
        // Wait for the child process to acquire the semaphore
        struct sembuf sembuf = {0, -1, SEM_UNDO};
        ret = semop(semid, &sembuf, 1);
        if (ret == -1) {
            perror("semop");
            exit(1);
        }

        // Print a message
        printf("Parent process acquired the semaphore\n");

        // Release the semaphore
        sembuf.sem_op = 1;
        ret = semop(semid, &sembuf, 1);
        if (ret == -1) {
            perror("semop");
            exit(1);
        }

        // Wait for the child process to finish
        int status;
        waitpid(pid, &status, 0);

        // Remove the semaphore set
        ret = semctl(semid, 0, IPC_RMID);
        if (ret == -1) {
            perror("semctl");
            exit(1);
        }
    }
    // Child process
    else {
        // Acquire the semaphore
        struct sembuf sembuf = {1, -1, SEM_UNDO};
        ret = semop(semid, &sembuf, 1);
        if (ret == -1) {
            perror("semop");
            exit(1);
        }

        // Print a message
        printf("Child process acquired the semaphore\n");

        // Release the semaphore
        sembuf.sem_op = 1;
        ret = semop(semid, &sembuf, 1);
        if (ret == -1) {
            perror("semop");
            exit(1);
        }
    }

    return 0;
}