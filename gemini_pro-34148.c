//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>

int main() {
    // Create a shared memory segment
    int shmid = shmget(IPC_PRIVATE, 1024, 0666);
    if (shmid == -1) {
        perror("shmget");
        return EXIT_FAILURE;
    }

    // Attach the shared memory segment to the current process
    void *shmptr = shmat(shmid, NULL, 0);
    if (shmptr == (void *)-1) {
        perror("shmat");
        return EXIT_FAILURE;
    }

    // Write a message to the shared memory segment
    sprintf(shmptr, "Hello, world!");

    // Detach the shared memory segment from the current process
    if (shmdt(shmptr) == -1) {
        perror("shmdt");
        return EXIT_FAILURE;
    }

    // Wait for the other process to attach to the shared memory segment
    sleep(1);

    // Read the message from the shared memory segment
    printf("%s\n", shmptr);

    // Detach the shared memory segment from the current process
    if (shmdt(shmptr) == -1) {
        perror("shmdt");
        return EXIT_FAILURE;
    }

    // Destroy the shared memory segment
    if (shmctl(shmid, IPC_RMID, NULL) == -1) {
        perror("shmctl");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}