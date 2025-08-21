//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <sys/wait.h>

#define PIPE_SIZE 100

void generate_random_greeting(char* greeting) {
    int rand_num = rand() % 3;
    switch(rand_num) {
        case 0: strcpy(greeting, "Hello, World!"); break;
        case 1: strcpy(greeting, "Hi, there!"); break;
        case 2: strcpy(greeting, "Hey, how's it going?"); break;
    }
}

int main() {
    pid_t child_pid;
    int fd[2];
    char message[PIPE_SIZE];
    char greeting[PIPE_SIZE];

    if (pipe(fd) < 0) {
        perror("pipe failed");
        exit(EXIT_FAILURE);
    }

    child_pid = fork();

    if (child_pid < 0) {
        perror("fork failed");
        exit(EXIT_FAILURE);
    }

    if (child_pid > 0) {
        close(fd[0]); // close read end of pipe in parent process

        generate_random_greeting(greeting);
        write(fd[1], greeting, strlen(greeting) + 1); // write greeting to child process
        close(fd[1]); // close write end of pipe in parent process

        wait(NULL); // wait for child process to finish
    } else {
        close(fd[1]); // close write end of pipe in child process

        read(fd[0], message, PIPE_SIZE); // read message from parent process
        printf("Received message: %s\n", message);
        close(fd[0]); // close read end of pipe in child process

        printf("Child process saying: %s\n", greeting);
        exit(EXIT_SUCCESS);
    }

    return 0;
}