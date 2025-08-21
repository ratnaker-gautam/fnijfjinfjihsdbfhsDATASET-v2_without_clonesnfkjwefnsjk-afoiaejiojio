//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define MESSAGE_SIZE 1024

// Structure to store message data
struct message {
    char data[MESSAGE_SIZE];
};

// Function to send message to another process
void send_message(int shmid, const char *message) {
    // Get the shared memory address
    char *shm_addr = (char *)shmat(shmid, NULL, 0);
    if (shm_addr == (char *)-1) {
        perror("shmat");
        exit(EXIT_FAILURE);
    }

    // Copy message data to shared memory
    memcpy(shm_addr, message, strlen(message));

    // Unmap shared memory
    shmctl(shmid, IPC_RMID, NULL);
}

// Function to receive message from another process
void receive_message(int shmid) {
    // Get the shared memory address
    char *shm_addr = (char *)shmat(shmid, NULL, 0);
    if (shm_addr == (char *)-1) {
        perror("shmat");
        exit(EXIT_FAILURE);
    }

    // Read message data from shared memory
    char message[MESSAGE_SIZE];
    memcpy(message, shm_addr, MESSAGE_SIZE);

    // Print received message
    printf("Received message: %s\n", message);

    // Unmap shared memory
    shmctl(shmid, IPC_RMID, NULL);
}

int main() {
    // Create a shared memory segment
    int shmid = shmget(IPC_PRIVATE, MESSAGE_SIZE, IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("shmget");
        exit(EXIT_FAILURE);
    }

    // Fork a new process to send message
    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        char message[] = "Hello, parent!";
        send_message(shmid, message);
        exit(EXIT_SUCCESS);
    } else {
        // Parent process
        receive_message(shmid);
    }

    return 0;
}