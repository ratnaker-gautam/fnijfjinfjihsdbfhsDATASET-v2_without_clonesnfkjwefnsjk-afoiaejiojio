//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>

int main() {
    // Create a shared memory segment
    int shmid = shmget(IPC_PRIVATE, 1024, IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("shmget");
        exit(1);
    }

    // Attach the shared memory segment to the current process
    char *shm = shmat(shmid, NULL, 0);
    if (shm == (char *)-1) {
        perror("shmat");
        exit(1);
    }

    // Write to the shared memory segment
    sprintf(shm, "Hello, world!");

    // Detach the shared memory segment from the current process
    shmdt(shm);

    // Fork a child process
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(1);
    }

    // In the child process, read from the shared memory segment
    if (pid == 0) {
        char *shm = shmat(shmid, NULL, 0);
        if (shm == (char *)-1) {
            perror("shmat");
            exit(1);
        }

        printf("%s\n", shm);

        // Detach the shared memory segment from the child process
        shmdt(shm);
    }

    // In the parent process, wait for the child process to finish
    else {
        wait(NULL);

        // Destroy the shared memory segment
        shmctl(shmid, IPC_RMID, NULL);
    }

    return 0;
}