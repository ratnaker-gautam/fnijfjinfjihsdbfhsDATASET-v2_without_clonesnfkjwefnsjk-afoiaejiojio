//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>

// Define the semaphore key
#define SEM_KEY 1234

// Define the number of semaphores
#define NUM_SEMS 1

// Define the initial value of the semaphore
#define INIT_VAL 1

// Define the semaphore operations
#define SEM_ACQUIRE -1
#define SEM_RELEASE 1

// Function to acquire the semaphore
int acquire_semaphore(int semid) {
    struct sembuf op;

    op.sem_num = 0;
    op.sem_op = SEM_ACQUIRE;
    op.sem_flg = 0;

    return semop(semid, &op, 1);
}

// Function to release the semaphore
int release_semaphore(int semid) {
    struct sembuf op;

    op.sem_num = 0;
    op.sem_op = SEM_RELEASE;
    op.sem_flg = 0;

    return semop(semid, &op, 1);
}

int main() {
    // Create the semaphore
    int semid = semget(SEM_KEY, NUM_SEMS, IPC_CREAT | 0666);
    if (semid == -1) {
        perror("semget");
        exit(1);
    }

    // Initialize the semaphore
    if (semctl(semid, 0, SETVAL, INIT_VAL) == -1) {
        perror("semctl");
        exit(1);
    }

    // Get the process ID
    pid_t pid = getpid();

    // Print the process ID
    printf("Process ID: %d\n", pid);

    // Acquire the semaphore
    if (acquire_semaphore(semid) == -1) {
        perror("acquire_semaphore");
        exit(1);
    }

    // Perform the critical section
    for (int i = 0; i < 10; i++) {
        printf("Process %d: %d\n", pid, i);
        sleep(1);
    }

    // Release the semaphore
    if (release_semaphore(semid) == -1) {
        perror("release_semaphore");
        exit(1);
    }

    // Delete the semaphore
    if (semctl(semid, 0, IPC_RMID) == -1) {
        perror("semctl");
        exit(1);
    }

    return 0;
}