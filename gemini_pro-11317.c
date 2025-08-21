//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>

// Define the semaphore key
#define SEM_KEY 1234

// Define the number of semaphores
#define NUM_SEMS 2

// Define the semaphore operations
#define SEM_OP_INCREMENT 1
#define SEM_OP_DECREMENT -1

int main() {
    // Get the semaphore set
    int sem_set_id = semget(SEM_KEY, NUM_SEMS, IPC_CREAT | 0666);
    if (sem_set_id == -1) {
        perror("semget");
        exit(1);
    }

    // Initialize the semaphores
    semctl(sem_set_id, 0, SETVAL, 0);
    semctl(sem_set_id, 1, SETVAL, 0);

    // Create a child process
    pid_t child_pid = fork();
    if (child_pid == -1) {
        perror("fork");
        exit(1);
    }

    // Parent process
    if (child_pid > 0) {
        // Wait for the child process to increment the semaphore
        struct sembuf sem_op;
        sem_op.sem_num = 0;
        sem_op.sem_op = SEM_OP_INCREMENT;
        sem_op.sem_flg = 0;
        semop(sem_set_id, &sem_op, 1);

        // Print a message
        printf("Parent process: The child process has incremented the semaphore.\n");

        // Decrement the semaphore
        sem_op.sem_num = 0;
        sem_op.sem_op = SEM_OP_DECREMENT;
        sem_op.sem_flg = 0;
        semop(sem_set_id, &sem_op, 1);
    }
    // Child process
    else {
        // Increment the semaphore
        struct sembuf sem_op;
        sem_op.sem_num = 0;
        sem_op.sem_op = SEM_OP_INCREMENT;
        sem_op.sem_flg = 0;
        semop(sem_set_id, &sem_op, 1);

        // Print a message
        printf("Child process: I have incremented the semaphore.\n");

        // Decrement the semaphore
        sem_op.sem_num = 0;
        sem_op.sem_op = SEM_OP_DECREMENT;
        sem_op.sem_flg = 0;
        semop(sem_set_id, &sem_op, 1);
    }

    // Delete the semaphore set
    semctl(sem_set_id, 0, IPC_RMID);

    return 0;
}