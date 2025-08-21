//Code Llama-13B DATASET v1.0 Category: Interprocess communication ; Style: Dennis Ritchie
/*
 * A unique C Interprocess communication example program
 *
 * This program uses a shared memory segment to store a simple message
 * and a semaphore to synchronize access to the message.
 *
 * Compile with:
 *   gcc -o ipc_example ipc_example.c -lpthread
 *
 * Run with:
 *   ./ipc_example
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <unistd.h>

#define MESSAGE_SIZE 100

// Shared memory segment
int shm_id;
char *shm;

// Semaphore
int sem_id;
struct sembuf sem_buf;

int main(void) {
    // Create shared memory segment
    shm_id = shmget(IPC_PRIVATE, MESSAGE_SIZE, IPC_CREAT | 0666);
    if (shm_id == -1) {
        perror("shmget");
        exit(1);
    }

    // Attach shared memory segment
    shm = shmat(shm_id, NULL, 0);
    if (shm == (char *) -1) {
        perror("shmat");
        exit(1);
    }

    // Create semaphore
    sem_id = semget(IPC_PRIVATE, 1, IPC_CREAT | 0666);
    if (sem_id == -1) {
        perror("semget");
        exit(1);
    }

    // Initialize semaphore
    sem_buf.sem_num = 0;
    sem_buf.sem_op = 1;
    sem_buf.sem_flg = 0;

    // Parent process
    if (fork() == 0) {
        // Wait for semaphore
        semop(sem_id, &sem_buf, 1);

        // Write message to shared memory
        sprintf(shm, "Hello, world!");

        // Signal semaphore
        sem_buf.sem_op = -1;
        semop(sem_id, &sem_buf, 1);

        exit(0);
    }

    // Child process
    if (fork() == 0) {
        // Wait for semaphore
        semop(sem_id, &sem_buf, 1);

        // Read message from shared memory
        printf("%s\n", shm);

        // Signal semaphore
        sem_buf.sem_op = -1;
        semop(sem_id, &sem_buf, 1);

        exit(0);
    }

    // Wait for child processes to finish
    wait(NULL);
    wait(NULL);

    // Detach shared memory segment
    shmdt(shm);

    // Destroy shared memory segment
    shmctl(shm_id, IPC_RMID, NULL);

    // Destroy semaphore
    semctl(sem_id, 0, IPC_RMID, NULL);

    return 0;
}