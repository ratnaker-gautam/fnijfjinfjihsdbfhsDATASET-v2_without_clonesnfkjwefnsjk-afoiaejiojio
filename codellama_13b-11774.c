//Code Llama-13B DATASET v1.0 Category: Interprocess communication ; Style: detailed
/*
 * Interprocess Communication Example Program
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>

#define SHM_SIZE 1024
#define SHM_KEY 0x1234

int main() {
    // Create shared memory
    int shmid = shmget(SHM_KEY, SHM_SIZE, IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("shmget");
        exit(1);
    }

    // Attach shared memory to process
    char *shm = shmat(shmid, NULL, 0);
    if (shm == (char *) -1) {
        perror("shmat");
        exit(1);
    }

    // Write to shared memory
    sprintf(shm, "Hello, World!");

    // Create a child process
    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        // Read from shared memory
        printf("%s\n", shm);

        // Detach shared memory from process
        if (shmdt(shm) == -1) {
            perror("shmdt");
            exit(1);
        }

        // Exit child process
        exit(0);
    } else if (pid > 0) {
        // Parent process
        // Wait for child process to exit
        wait(NULL);

        // Detach shared memory from process
        if (shmdt(shm) == -1) {
            perror("shmdt");
            exit(1);
        }

        // Delete shared memory
        if (shmctl(shmid, IPC_RMID, NULL) == -1) {
            perror("shmctl");
            exit(1);
        }

        // Exit parent process
        exit(0);
    } else {
        perror("fork");
        exit(1);
    }

    return 0;
}