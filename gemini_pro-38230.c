//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <unistd.h>

// Create a semaphore set with the given number of semaphores
int create_semaphore_set(int num_sems) {
    // Create a semaphore set with the given number of semaphores
    int sem_set_id = semget(IPC_PRIVATE, num_sems, IPC_CREAT | 0666);
    if (sem_set_id == -1) {
        perror("semget");
        exit(1);
    }

    // Initialize the semaphores to the given values
    for (int i = 0; i < num_sems; i++) {
        if (semctl(sem_set_id, i, SETVAL, 0) == -1) {
            perror("semctl");
            exit(1);
        }
    }

    return sem_set_id;
}

// Destroy the semaphore set with the given ID
void destroy_semaphore_set(int sem_set_id) {
    // Destroy the semaphore set with the given ID
    if (semctl(sem_set_id, 0, IPC_RMID) == -1) {
        perror("semctl");
        exit(1);
    }
}

// Acquire the semaphore with the given index in the semaphore set
void acquire_semaphore(int sem_set_id, int sem_index) {
    // Acquire the semaphore with the given index in the semaphore set
    struct sembuf sem_op;
    sem_op.sem_num = sem_index;
    sem_op.sem_op = -1;
    sem_op.sem_flg = 0;
    if (semop(sem_set_id, &sem_op, 1) == -1) {
        perror("semop");
        exit(1);
    }
}

// Release the semaphore with the given index in the semaphore set
void release_semaphore(int sem_set_id, int sem_index) {
    // Release the semaphore with the given index in the semaphore set
    struct sembuf sem_op;
    sem_op.sem_num = sem_index;
    sem_op.sem_op = 1;
    sem_op.sem_flg = 0;
    if (semop(sem_set_id, &sem_op, 1) == -1) {
        perror("semop");
        exit(1);
    }
}

// Main function
int main() {
    // Create a semaphore set with two semaphores
    int sem_set_id = create_semaphore_set(2);

    // Acquire the first semaphore
    acquire_semaphore(sem_set_id, 0);

    // Do something critical
    printf("Doing something critical...\n");

    // Release the first semaphore
    release_semaphore(sem_set_id, 0);

    // Acquire the second semaphore
    acquire_semaphore(sem_set_id, 1);

    // Do something else critical
    printf("Doing something else critical...\n");

    // Release the second semaphore
    release_semaphore(sem_set_id, 1);

    // Destroy the semaphore set
    destroy_semaphore_set(sem_set_id);

    return 0;
}