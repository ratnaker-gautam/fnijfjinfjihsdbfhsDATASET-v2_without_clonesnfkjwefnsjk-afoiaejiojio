//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_STR_LEN 1024
#define DEF_MSG "Hello, world!"

void recursive_msg_send(pid_t pid);
void recursive_msg_recv(pid_t pid);

int main() {
    pid_t p1, p2;
    char message[MAX_STR_LEN];

    // Create two processes
    p1 = fork();
    if (p1 < 0) {
        perror("fork() failed");
        return 1;
    }
    if (p1 == 0) {
        // Child process
        recursive_msg_send(getppid());
        exit(0);
    }

    p2 = fork();
    if (p2 < 0) {
        perror("fork() failed");
        return 1;
    }
    if (p2 == 0) {
        // Child process
        recursive_msg_recv(getppid());
        exit(0);
    }

    // Parent process
    wait(NULL);
    wait(NULL);

    return 0;
}

void recursive_msg_send(pid_t pid) {
    char message[MAX_STR_LEN];

    // Create a new process
    pid_t new_pid = fork();
    if (new_pid < 0) {
        perror("fork() failed");
        return;
    }
    if (new_pid == 0) {
        // Child process
        snprintf(message, MAX_STR_LEN, "Received message from %d", pid);
        recursive_msg_send(getppid());
        exit(0);
    }

    // Parent process
    char *message_ptr = message;
    while (*message_ptr != '\0') {
        // Send message to parent process
        write(STDOUT_FILENO, message_ptr, strlen(message_ptr));
        message_ptr += strlen(message_ptr) + 1;
    }
}

void recursive_msg_recv(pid_t pid) {
    char message[MAX_STR_LEN];

    // Create a new process
    pid_t new_pid = fork();
    if (new_pid < 0) {
        perror("fork() failed");
        return;
    }
    if (new_pid == 0) {
        // Child process
        char *message_ptr = message;
        while (*message_ptr != '\0') {
            // Receive message from parent process
            read(STDIN_FILENO, message_ptr, strlen(message_ptr));
            message_ptr += strlen(message_ptr) + 1;
        }
        exit(0);
    }

    // Parent process
    snprintf(message, MAX_STR_LEN, "Received message from %d", pid);
    recursive_msg_recv(getppid());
}