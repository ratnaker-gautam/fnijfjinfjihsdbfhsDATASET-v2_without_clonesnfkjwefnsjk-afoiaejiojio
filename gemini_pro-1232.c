//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>

#define SEM_KEY 0x1234
#define SHM_KEY 0x5678

int main() {
    // Create a shared memory segment.
    int shmid = shmget(SHM_KEY, 1024, IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("shmget");
        exit(EXIT_FAILURE);
    }

    // Attach the shared memory segment to the current process.
    void *shmaddr = shmat(shmid, NULL, 0);
    if (shmaddr == (void *)-1) {
        perror("shmat");
        exit(EXIT_FAILURE);
    }

    // Create a semaphore set.
    int semid = semget(SEM_KEY, 1, IPC_CREAT | 0666);
    if (semid == -1) {
        perror("semget");
        exit(EXIT_FAILURE);
    }

    // Initialize the semaphore to 1.
    semctl(semid, 0, SETVAL, 1);

    // Write to the shared memory segment.
    semop(semid, &(struct sembuf){0, -1, 0}, 1);
    sprintf(shmaddr, "Hello, world!");
    semop(semid, &(struct sembuf){0, 1, 0}, 1);

    // Wait for the user to press Enter.
    printf("Press Enter to continue...");
    getchar();

    // Detach the shared memory segment from the current process.
    shmdt(shmaddr);

    // Destroy the shared memory segment.
    shmctl(shmid, IPC_RMID, NULL);

    // Destroy the semaphore set.
    semctl(semid, 0, IPC_RMID);

    return EXIT_SUCCESS;
}