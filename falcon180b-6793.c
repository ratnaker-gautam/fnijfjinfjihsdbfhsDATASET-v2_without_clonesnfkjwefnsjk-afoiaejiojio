//Falcon-180B DATASET v1.0 Category: System administration ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    pid_t child_pid;
    int fd[2]; // file descriptors for pipe communication
    char input_buffer[BUFFER_SIZE];
    char *token;

    // create pipe for communication between parent and child
    if (pipe(fd) == -1) {
        fprintf(stderr, "Pipe failed");
        return 1;
    }

    child_pid = fork();

    if (child_pid < 0) { // error occurred
        fprintf(stderr, "Fork Failed");
        return 1;
    } else if (child_pid > 0) { // parent process
        close(fd[0]); // close reading end of pipe in parent
        write(fd[1], "Hello, my love. How can I assist you today? ", 46); // write message to child
        close(fd[1]); // close writing end of pipe in parent
        wait(NULL); // wait for child to exit
    } else { // child process
        close(fd[1]); // close writing end of pipe in child
        read(fd[0], input_buffer, BUFFER_SIZE); // read message from parent
        token = strtok(input_buffer, " "); // tokenize input buffer
        if (strcmp(token, "ls") == 0) {
            system("ls");
        } else if (strcmp(token, "mkdir") == 0) {
            token = strtok(NULL, " ");
            mkdir(token, S_IRWXU | S_IRWXG | S_IROTH | S_IXOTH);
        } else if (strcmp(token, "touch") == 0) {
            token = strtok(NULL, " ");
            open(token, O_CREAT | O_WRONLY, S_IRWXU);
        } else {
            fprintf(stderr, "Invalid command");
        }
        close(fd[0]); // close reading end of pipe in child
        exit(0); // exit child process
    }

    return 0;
}