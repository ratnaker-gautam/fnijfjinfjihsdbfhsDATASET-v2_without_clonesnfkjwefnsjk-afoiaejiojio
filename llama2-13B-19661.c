//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/mman.h>

#define MESSAGE_SIZE 1024

void* create_pipe(void) {
    int fd[2];
    pipe(fd);
    return mmap(NULL, MESSAGE_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd[0], 0);
}

void send_message(void* pipe, char* message) {
    write(pipe, message, strlen(message));
}

char* receive_message(void* pipe) {
    char buffer[MESSAGE_SIZE];
    read(pipe, buffer, MESSAGE_SIZE);
    return buffer;
}

int main() {
    // Create a pipe for interprocess communication
    void* pipe = create_pipe();

    // Fork a new process to handle the communication
    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } else if (pid == 0) {
        // Child process
        char message[] = "Hello from child process!";
        send_message(pipe, message);
        exit(0);
    } else {
        // Parent process
        char buffer[MESSAGE_SIZE];
        receive_message(pipe);
        printf("Received message: %s\n", buffer);
    }

    // Close the pipe
    close(pipe);

    return 0;
}