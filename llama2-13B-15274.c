//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/shm.h>
#include <sys/ipc.h>

#define MSG_SIZE 1024

int main() {
    // Create a shared memory segment
    int shmid = shmget(IPC_PRIVATE, 1024, IPC_CREAT | 0644);
    if (shmid < 0) {
        perror("shmget() failed");
        return 1;
    }

    // Attach to the shared memory segment
    char *shm = mmap(NULL, 1024, PROT_READ | PROT_WRITE, MAP_SHARED, shmid, 0);
    if (shm == MAP_FAILED) {
        perror("mmap() failed");
        return 1;
    }

    // Create a pipe for communication
    int fd[2];
    if (pipe(fd) < 0) {
        perror("pipe() failed");
        return 1;
    }

    // Fork a child process
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork() failed");
        return 1;
    }
    if (pid == 0) {
        // Child process
        close(fd[0]);
        char *msg = "Hello, parent!";
        write(fd[1], msg, strlen(msg));
        exit(0);
    } else {
        // Parent process
        close(fd[1]);
        char buff[MSG_SIZE];
        read(fd[0], buff, MSG_SIZE);
        printf("Received message: %s\n", buff);
        exit(0);
    }

    // Unmap the shared memory segment
    munmap(shm, 1024);

    return 0;
}