//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define SHM_SIZE 1024  // Size of shared memory segment

int main() {
    // Create a shared memory segment
    int shmid = shmget(IPC_PRIVATE, SHM_SIZE, IPC_CREAT | 0666);
    if (shmid < 0) {
        perror("shmget");
        exit(EXIT_FAILURE);
    }

    // Attach the shared memory segment to the current process
    char *shm = shmat(shmid, NULL, 0);
    if (shm == (void *)-1) {
        perror("shmat");
        exit(EXIT_FAILURE);
    }

    // Write to the shared memory segment
    sprintf(shm, "Hello, world!");

    // Detach the shared memory segment from the current process
    shmdt(shm);

    // Fork a child process
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    // In the child process, read from the shared memory segment
    if (pid == 0) {
        char *shm = shmat(shmid, NULL, 0);
        if (shm == (void *)-1) {
            perror("shmat");
            exit(EXIT_FAILURE);
        }

        printf("Child process reading from shared memory: %s\n", shm);

        // Detach the shared memory segment from the child process
        shmdt(shm);
    }

    // In the parent process, wait for the child process to finish
    else {
        waitpid(pid, NULL, 0);

        // Detach the shared memory segment from the parent process
        shmdt(shm);

        // Remove the shared memory segment
        shmctl(shmid, IPC_RMID, NULL);
    }

    return EXIT_SUCCESS;
}