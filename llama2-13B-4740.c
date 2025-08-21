//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define SHM_SIZE 4096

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

void shm_free(void* shm) {
    munmap(shm, strlen(shm));
    shmctl(IPC_PRIVATE, IPC_RMID, 0);
}

int main() {
    // Create a shared memory segment
    void* shm = shm_alloc(SHM_SIZE);
    if (shm == MAP_FAILED) {
        perror("shm_alloc");
        exit(EXIT_FAILURE);
    }

    // Fork two processes
    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        char* message = "Hello from child!";
        strcpy(shm, message);
    } else {
        // Parent process
        char* message = "Hello from parent!";
        strcpy(shm, message);
    }

    // Communicate through shared memory
    wait(NULL);

    // Print the message from the other process
    char* other_message = shm;
    printf("Received message from other process: %s\n", other_message);

    // Clean up
    shm_free(shm);
    return 0;
}