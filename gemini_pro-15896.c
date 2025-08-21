//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>

#define SEM_KEY 1234

int main() {
    // Create a semaphore set with 1 semaphore
    int sem_id = semget(SEM_KEY, 1, IPC_CREAT | 0666);
    if (sem_id == -1) {
        perror("semget");
        exit(EXIT_FAILURE);
    }

    // Initialize the semaphore to 1
    semctl(sem_id, 0, SETVAL, 1);

    // Get the current process ID
    pid_t pid = getpid();

    // Fork a child process
    pid_t child_pid = fork();
    if (child_pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    // Parent process
    if (child_pid != 0) {
        // Wait for the child process to finish
        waitpid(child_pid, NULL, 0);

        // Print the message
        printf("Parent process (%d) acquired the semaphore\n", pid);
    }
    // Child process
    else {
        // Acquire the semaphore
        struct sembuf sem_op;
        sem_op.sem_num = 0;
        sem_op.sem_op = -1;
        sem_op.sem_flg = 0;
        if (semop(sem_id, &sem_op, 1) == -1) {
            perror("semop");
            exit(EXIT_FAILURE);
        }

        // Print the message
        printf("Child process (%d) acquired the semaphore\n", pid);

        // Release the semaphore
        sem_op.sem_op = 1;
        if (semop(sem_id, &sem_op, 1) == -1) {
            perror("semop");
            exit(EXIT_FAILURE);
        }
    }

    // Remove the semaphore set
    if (semctl(sem_id, 0, IPC_RMID) == -1) {
        perror("semctl");
        exit(EXIT_FAILURE);
    }

    return EXIT_SUCCESS;
}