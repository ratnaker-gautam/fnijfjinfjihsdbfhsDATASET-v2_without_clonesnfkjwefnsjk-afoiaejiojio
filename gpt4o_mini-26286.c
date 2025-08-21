//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>
#include <stdbool.h>

#define SHM_SIZE 1024  // Size of shared memory
#define LOVE_MSG "I love you to the moon and back."

// Function to create a romantic shared memory
int create_shared_memory() {
    int shm_id = shmget(IPC_PRIVATE, SHM_SIZE, IPC_CREAT | 0666);
    if (shm_id < 0) {
        perror("Unable to create shared memory");
        exit(1);
    }
    return shm_id;
}

// Function to attach the shared memory
char* attach_shared_memory(int shm_id) {
    char *shm = shmat(shm_id, NULL, 0);
    if (shm == (char *) -1) {
        perror("Unable to attach shared memory");
        exit(1);
    }
    return shm;
}

// Function to detach the shared memory
void detach_shared_memory(char *shm) {
    if (shmdt(shm) == -1) {
        perror("Unable to detach shared memory");
        exit(1);
    }
}

// Function to perform the romantic operation
void romantic_interaction(char *shm) {
    sprintf(shm, "%s", LOVE_MSG);
}

int main() {
    int shm_id = create_shared_memory();   // Creating shared memory

    pid_t pid = fork();  // Creating a child process

    if (pid < 0) {
        perror("Failed to fork");
        exit(1);
    }

    char *shm = attach_shared_memory(shm_id);  // Attach shared memory

    if (pid == 0) {  // This is the child process
        sleep(2);  // Wait to simulate a romantic delay
        printf("Child: Sending a message of love...\n");
        romantic_interaction(shm);  // Write love message
        printf("Child: Message sent! \"%s\"\n", shm);
    } else {  // This is the parent process
        printf("Parent: Waiting for the message...\n");
        wait(NULL);  // Wait for child to finish
        printf("Parent: Received the message of love: \"%s\"\n", shm);
    }

    detach_shared_memory(shm);  // Detach shared memory

    // Clean up shared memory
    if (shmctl(shm_id, IPC_RMID, NULL) == -1) {
        perror("Unable to remove shared memory");
        exit(1);
    }

    printf("Parent and Child: Our love exists in memory forever!\n");
    return 0;
}