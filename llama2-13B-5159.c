//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define SHM_KEY 0xdeadbeef
#define SHM_SIZE 1024

void *shm_addr;

int main() {
    key_t key = SHM_KEY;
    int shmid = shmget(key, SHM_SIZE, IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("shmget");
        return 1;
    }

    shm_addr = mmap(NULL, SHM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, shmid, 0);
    if (shm_addr == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    // Create a shared message buffer
    char *message = "Hello, world!";
    strcpy(shm_addr, message);

    // Fork a new process
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        // Child process
        printf("Received message: %s\n", shm_addr);

        // Modify the shared message buffer
        char *new_message = "Hello, world again!";
        strcpy(shm_addr, new_message);

        // Exit the child process
        exit(0);
    } else {
        // Parent process
        printf("Sent message: %s\n", shm_addr);

        // Wait for the child process to exit
        wait(NULL);
    }

    // Unmap the shared memory
    munmap(shm_addr, SHM_SIZE);

    return 0;
}