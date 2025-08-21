//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>

#define SHM_NAME "curious_communication"
#define MESSAGE_LEN 1024

int main() {
    // Create a shared memory segment
    int shmid = shmget(SHM_NAME, MESSAGE_LEN, IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("shmget() failed");
        return 1;
    }

    // Create a pipe for communication
    int fd[2];
    if (pipe(fd) == -1) {
        perror("pipe() failed");
        return 1;
    }

    // Fork a child process
    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        close(fd[0]);
        char message[MESSAGE_LEN];
        read(fd[1], message, MESSAGE_LEN);
        printf("Received message: %s\n", message);
        // Do some work...
        sleep(5);
        char new_message[] = "Hello from the child!";
        write(fd[1], new_message, strlen(new_message));
    } else {
        // Parent process
        close(fd[1]);
        char message[MESSAGE_LEN];
        read(fd[0], message, MESSAGE_LEN);
        printf("Received message: %s\n", message);
        // Do some work...
        sleep(5);
        char new_message[] = "Hello from the parent!";
        write(fd[0], new_message, strlen(new_message));
    }

    // Close the shared memory segment
    shmctl(shmid, IPC_RMID, 0);

    return 0;
}