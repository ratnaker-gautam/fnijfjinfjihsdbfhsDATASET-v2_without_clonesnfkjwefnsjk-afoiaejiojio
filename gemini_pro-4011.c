//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>

// Define the semaphore key
#define SEM_KEY 1234

// Define the number of semaphores
#define SEM_NUM 2

// Define the semaphore operations
#define SEM_OP_LOCK -1
#define SEM_OP_UNLOCK 1

// Initialize the semaphores
int init_sems(int semid) {
    // Initialize the first semaphore to 1 (unlocked)
    if (semctl(semid, 0, SETVAL, 1) == -1) {
        perror("semctl");
        return -1;
    }

    // Initialize the second semaphore to 0 (locked)
    if (semctl(semid, 1, SETVAL, 0) == -1) {
        perror("semctl");
        return -1;
    }

    return 0;
}

// Lock a semaphore
int lock_sem(int semid, int semnum) {
    // Perform a semaphore operation to lock the semaphore
    struct sembuf op = {semnum, SEM_OP_LOCK, 0};
    if (semop(semid, &op, 1) == -1) {
        perror("semop");
        return -1;
    }

    return 0;
}

// Unlock a semaphore
int unlock_sem(int semid, int semnum) {
    // Perform a semaphore operation to unlock the semaphore
    struct sembuf op = {semnum, SEM_OP_UNLOCK, 0};
    if (semop(semid, &op, 1) == -1) {
        perror("semop");
        return -1;
    }

    return 0;
}

// Create a semaphore set
int create_semset() {
    // Create a semaphore set with the specified key and number of semaphores
    int semid = semget(SEM_KEY, SEM_NUM, IPC_CREAT | IPC_EXCL | 0666);
    if (semid == -1) {
        perror("semget");
        return -1;
    }

    // Initialize the semaphores
    if (init_sems(semid) == -1) {
        return -1;
    }

    return semid;
}

// Delete a semaphore set
int delete_semset(int semid) {
    // Delete the semaphore set
    if (semctl(semid, 0, IPC_RMID) == -1) {
        perror("semctl");
        return -1;
    }

    return 0;
}

// Main program
int main() {
    // Create a semaphore set
    int semid = create_semset();
    if (semid == -1) {
        return EXIT_FAILURE;
    }

    // Lock the first semaphore
    if (lock_sem(semid, 0) == -1) {
        return EXIT_FAILURE;
    }

    // Unlock the second semaphore
    if (unlock_sem(semid, 1) == -1) {
        return EXIT_FAILURE;
    }

    // Delete the semaphore set
    if (delete_semset(semid) == -1) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}