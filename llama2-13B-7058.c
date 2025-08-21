//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define SHM_SIZE 4096

void *shm_addr;

int main() {
    key_t key = IPC_PRIVATE;
    int shm_id = shmget(key, SHM_SIZE, IPC_CREAT | 0644);
    if (shm_id < 0) {
        perror("shmget");
        return 1;
    }

    shm_addr = mmap(NULL, SHM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, shm_id, 0);
    if (shm_addr == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    printf("Parent process created shared memory with id %d and address %p\n", shm_id, shm_addr);

    // Child process connects to shared memory
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }
    if (pid == 0) { // Child process
        int shm_fd = shmget(key, SHM_SIZE, IPC_PRIVATE);
        if (shm_fd < 0) {
            perror("shmget");
            return 1;
        }
        char message[] = "Hello from child process!";
        write(shm_fd, message, strlen(message));
        close(shm_fd);
    } else { // Parent process
        int shm_fd = shmget(key, SHM_SIZE, IPC_PRIVATE);
        if (shm_fd < 0) {
            perror("shmget");
            return 1;
        }
        char message[SHM_SIZE];
        read(shm_fd, message, strlen(message));
        printf("Parent process received message from child process: %s\n", message);
        close(shm_fd);
    }

    return 0;
}