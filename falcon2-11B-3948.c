//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define BUF_SIZE 256

int main() {
    pid_t child = getpid();
    pid_t parent = getppid();

    // Create a pipe to communicate with parent process
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        perror("Error creating pipe");
        return 1;
    }

    // Create a shared memory segment to communicate with child process
    key_t key = ftok("ipc", 'a');
    int shmid = shmget(key, sizeof(int), 0666 | IPC_CREAT);
    if (shmid == -1) {
        perror("Error creating shared memory");
        return 1;
    }
    void *shm_addr = shmat(shmid, NULL, 0);
    if (shm_addr == (void *)-1) {
        perror("Error attaching to shared memory");
        return 1;
    }

    // Write a message to the shared memory segment
    int msg = 42;
    if (write(shm_addr, &msg, sizeof(int)) == -1) {
        perror("Error writing to shared memory");
        return 1;
    }

    // Wait for the child process to attach to the shared memory segment
    if (waitpid(child, NULL, WNOHANG) == -1) {
        perror("Error waiting for child process");
        return 1;
    }

    // Read the message from the shared memory segment
    int *ptr = (int *)shm_addr;
    if (*ptr == msg) {
        printf("Message received: %d\n", *ptr);
    } else {
        printf("Error reading from shared memory\n");
    }

    // Close the pipe to communicate with parent process
    close(pipefd[0]);
    close(pipefd[1]);

    // Clean up shared memory segment
    shmdt(shm_addr);
    shmctl(shmid, IPC_RMID, NULL);

    // Exit the parent process
    return 0;
}