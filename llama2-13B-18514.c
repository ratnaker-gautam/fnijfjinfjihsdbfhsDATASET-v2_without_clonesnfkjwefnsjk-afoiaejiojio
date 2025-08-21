//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define SHM_SIZE (1024 * 1024)  // 1 MB shared memory

typedef struct {
    int count;        // number of messages received
    char message[1024]; // message buffer
} message_t;

int main() {
    // Create a shared memory segment
    int shmid = shmget(IPC_PRIVATE, SHM_SIZE, IPC_CREAT | 0644);
    if (shmid < 0) {
        perror("shmget");
        return 1;
    }

    // Attach to the shared memory segment
    void *shm = mmap(NULL, SHM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, shmid, 0);
    if (shm == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    // Create a semaphore to synchronize the two processes
    int sem = semget(IPC_PRIVATE, 1, IPC_CREAT | 0644);
    if (sem < 0) {
        perror("semget");
        return 1;
    }

    // Fork a new process to send messages
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }
    if (pid == 0) {  // child process
        // Send messages to the parent process
        char *message = "Hello, parent!";
        while (1) {
            // Increment the message count
            message_t *msg = (message_t *)shm;
            msg->count++;
            // Send the message
            write(1, message, strlen(message));
            // Sleep for a bit before sending the next message
            sleep(1);
        }
    } else {  // parent process
        // Receive messages from the child process
        char *message = "Hello, child!";
        while (1) {
            // Wait for a message to arrive
            wait(NULL);
            // Read the message from the shared memory
            read(0, message, strlen(message));
            // Print the message
            printf("%s\n", message);
        }
    }

    return 0;
}