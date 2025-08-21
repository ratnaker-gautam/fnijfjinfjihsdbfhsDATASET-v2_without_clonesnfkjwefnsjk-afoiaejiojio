//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define SHM_NAME "my_shared_mem"
#define MSG_SIZE 1024

typedef struct {
    char message[MSG_SIZE];
    int sender;
} msg_t;

int main() {
    key_t key = IPC_PRIVATE;
    int shm_id = shmget(key, sizeof(msg_t), IPC_CREAT | 0644);
    if (shm_id < 0) {
        perror("shmget");
        return 1;
    }

    // Create a shared memory object
    void *shm = mmap(NULL, sizeof(msg_t), PROT_READ | PROT_WRITE, MAP_SHARED, shm_id, 0);
    if (shm == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    // Create a pipe for communication
    int pipe_fd[2];
    if (pipe(pipe_fd) < 0) {
        perror("pipe");
        return 1;
    }

    // Fork a child process to read from the shared memory
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }
    if (pid == 0) {
        close(pipe_fd[0]);
        // Child process reads from the shared memory
        char *msg = (char *)shm;
        printf("Received message from parent: %s\n", msg);
        exit(0);
    } else {
        close(pipe_fd[1]);
        // Parent process writes to the shared memory
        msg_t msg;
        msg.sender = getpid();
        strcpy(msg.message, "Hello from parent!");
        if (msync(shm, sizeof(msg_t), MS_ASYNC) == -1) {
            perror("msync");
            return 1;
        }
        // Write the message to the shared memory
        if (write(pipe_fd[1], &msg, sizeof(msg_t)) < 0) {
            perror("write");
            return 1;
        }
    }

    // Wait for the child process to finish
    wait(NULL);

    // Unmap the shared memory
    munmap(shm, sizeof(msg_t));

    return 0;
}