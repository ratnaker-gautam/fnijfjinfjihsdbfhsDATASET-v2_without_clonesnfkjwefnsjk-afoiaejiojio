//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/shm.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/ipc.h>

#define SHM_KEY 0x12345678
#define MSG_QUEUE_SIZE 1024

struct message {
    char *data;
    size_t len;
};

void *shm_create(size_t size) {
    int shmid = shmget(SHM_KEY, size, IPC_CREAT | 0644);
    if (shmid == -1) {
        perror("shmget");
        exit(EXIT_FAILURE);
    }
    return mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, shmid, 0);
}

void shm_send(int shmid, const char *data, size_t len) {
    struct message msg;
    msg.data = data;
    msg.len = len;
    if (msgsnd(shmid, &msg, len, 0) == -1) {
        perror("msgsnd");
        exit(EXIT_FAILURE);
    }
}

void *shm_recv(int shmid, size_t size) {
    struct message msg;
    msg.data = NULL;
    msg.len = 0;
    if (msgrcv(shmid, &msg, size, 0) == -1) {
        perror("msgrcv");
        exit(EXIT_FAILURE);
    }
    return msg.data;
}

int main() {
    int shmid1 = shmget(SHM_KEY, 1024, IPC_CREAT | 0644);
    if (shmid1 == -1) {
        perror("shmget");
        exit(EXIT_FAILURE);
    }

    // Create a shared memory segment for the message queue
    void *shm = shm_create(MSG_QUEUE_SIZE);
    if (shm == MAP_FAILED) {
        perror("mmap");
        exit(EXIT_FAILURE);
    }

    // Create a pipe for communication between processes
    int fd[2];
    pipe(fd);

    // Fork a new process to handle incoming messages
    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        close(fd[0]);
        dup2(fd[1], STDOUT_FILENO);
        close(fd[1]);
        shm_send(shmid1, "Hello from child process!", 14);
        exit(EXIT_SUCCESS);
    } else {
        // Parent process
        close(fd[1]);
        dup2(fd[0], STDIN_FILENO);
        close(fd[0]);

        // Receive the message from the child process
        char buffer[MSG_QUEUE_SIZE];
        size_t len = recv(fd, buffer, MSG_QUEUE_SIZE, 0);
        if (len == -1) {
            perror("recv");
            exit(EXIT_FAILURE);
        }
        printf("Received message from child process: %s\n", buffer);

        // Clean up and exit
        shmctl(shmid1, IPC_RMID, 0);
        exit(EXIT_SUCCESS);
    }

    return 0;
}