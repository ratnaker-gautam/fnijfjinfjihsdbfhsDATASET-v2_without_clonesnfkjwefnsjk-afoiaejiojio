//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/shm.h>
#include <sys/ipc.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024

void* shm_alloc(size_t size) {
    int shmid = shmget(IPC_PRIVATE, size, IPC_CREAT | 0644);
    if (shmid == -1) {
        perror("shmget");
        exit(EXIT_FAILURE);
    }
    void* shm = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, shmid, 0);
    if (shm == MAP_FAILED) {
        perror("mmap");
        exit(EXIT_FAILURE);
    }
    return shm;
}

int main() {
    // Create a shared memory segment
    void* shm = shm_alloc(BUFFER_SIZE);
    if (shm == MAP_FAILED) {
        perror("shm_alloc");
        exit(EXIT_FAILURE);
    }

    // Set up a message queue
    int q = msgget(IPC_PRIVATE, 0644 | IPC_CREAT);
    if (q == -1) {
        perror("msgget");
        exit(EXIT_FAILURE);
    }

    // Fork a child process
    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        close(q);
        // Write a message to the queue
        char message[] = "Hello from the child!";
        if (msgsnd(q, message, strlen(message), 0) == -1) {
            perror("msgsnd");
            exit(EXIT_FAILURE);
        }
        // Sleep for a bit
        sleep(2);
        // Exit the child process
        exit(EXIT_SUCCESS);
    } else {
        // Parent process
        close(q);
        // Receive the message from the queue
        char buffer[BUFFER_SIZE];
        if (msgrcv(q, buffer, BUFFER_SIZE, 0, 0) == -1) {
            perror("msgrcv");
            exit(EXIT_FAILURE);
        }
        printf("Received message from child: %s\n", buffer);
    }

    // Clean up
    if (shm != MAP_FAILED) {
        munmap(shm, BUFFER_SIZE);
    }
    if (q != -1) {
        msgctl(q, IPC_RMID, 0);
    }
    return 0;
}