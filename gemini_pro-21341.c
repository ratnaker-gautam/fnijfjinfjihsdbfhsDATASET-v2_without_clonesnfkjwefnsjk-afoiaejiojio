//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <unistd.h>

#define SHM_SIZE 1024  // Size of shared memory segment

int main() {
    // Create a shared memory segment
    int shmid = shmget(IPC_PRIVATE, SHM_SIZE, IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("shmget");
        exit(EXIT_FAILURE);
    }

    // Attach the shared memory segment to the current process
    void* shmptr = shmat(shmid, NULL, 0);
    if (shmptr == (void*)-1) {
        perror("shmat");
        exit(EXIT_FAILURE);
    }

    // Create a child process
    pid_t childpid = fork();
    if (childpid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (childpid == 0) {  // Child process
        // Write to the shared memory segment
        sprintf(shmptr, "Hello from the child process!");

        // Detach the shared memory segment from the current process
        if (shmdt(shmptr) == -1) {
            perror("shmdt");
            exit(EXIT_FAILURE);
        }

        // Exit the child process
        exit(EXIT_SUCCESS);
    } else {  // Parent process
        // Wait for the child process to finish
        wait(NULL);

        // Read from the shared memory segment
        printf("Message from the child process: %s\n", (char*)shmptr);

        // Detach the shared memory segment from the current process
        if (shmdt(shmptr) == -1) {
            perror("shmdt");
            exit(EXIT_FAILURE);
        }

        // Remove the shared memory segment
        if (shmctl(shmid, IPC_RMID, NULL) == -1) {
            perror("shmctl");
            exit(EXIT_FAILURE);
        }

        // Exit the parent process
        exit(EXIT_SUCCESS);
    }

    return 0;
}