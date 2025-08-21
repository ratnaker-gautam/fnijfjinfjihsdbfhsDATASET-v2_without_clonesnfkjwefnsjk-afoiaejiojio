//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>

// Define the size of the shared memory segment
#define SHM_SIZE 1024

int main() {
    // Create a shared memory segment
    int shm_id = shmget(IPC_PRIVATE, SHM_SIZE, IPC_CREAT | 0666);
    if (shm_id == -1) {
        perror("shmget");
        exit(1);
    }

    // Attach the shared memory segment to the current process
    char *shm_ptr = shmat(shm_id, NULL, 0);
    if (shm_ptr == (char *)-1) {
        perror("shmat");
        exit(1);
    }

    // Write a message to the shared memory segment
    sprintf(shm_ptr, "Hello from process %d", getpid());

    // Detach the shared memory segment from the current process
    if (shmdt(shm_ptr) == -1) {
        perror("shmdt");
        exit(1);
    }

    // Create a child process
    pid_t child_pid = fork();
    if (child_pid == -1) {
        perror("fork");
        exit(1);
    }

    // In the child process, read the message from the shared memory segment
    if (child_pid == 0) {
        // Attach the shared memory segment to the child process
        char *shm_ptr = shmat(shm_id, NULL, 0);
        if (shm_ptr == (char *)-1) {
            perror("shmat");
            exit(1);
        }

        // Read the message from the shared memory segment
        printf("Message from process %d: %s\n", getpid(), shm_ptr);

        // Detach the shared memory segment from the child process
        if (shmdt(shm_ptr) == -1) {
            perror("shmdt");
            exit(1);
        }
    }

    // In the parent process, wait for the child process to finish
    else {
        int status;
        waitpid(child_pid, &status, 0);

        // Remove the shared memory segment
        if (shmctl(shm_id, IPC_RMID, NULL) == -1) {
            perror("shmctl");
            exit(1);
        }
    }

    return 0;
}