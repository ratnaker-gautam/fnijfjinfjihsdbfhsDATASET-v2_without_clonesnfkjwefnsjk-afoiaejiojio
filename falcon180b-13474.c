//Falcon-180B DATASET v1.0 Category: System administration ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define BUFFER_SIZE 1024

int main() {
    int fd1, fd2;
    char input_buffer[BUFFER_SIZE];
    char output_buffer[BUFFER_SIZE];

    printf("Enter the name of the input file: ");
    fgets(input_buffer, BUFFER_SIZE, stdin);
    input_buffer[strcspn(input_buffer, "\n")] = '\0';

    fd1 = open(input_buffer, O_RDONLY);
    if (fd1 == -1) {
        perror("Error opening input file");
        exit(1);
    }

    printf("Enter the name of the output file: ");
    fgets(output_buffer, BUFFER_SIZE, stdin);
    output_buffer[strcspn(output_buffer, "\n")] = '\0';

    fd2 = open(output_buffer, O_WRONLY | O_CREAT, 0644);
    if (fd2 == -1) {
        perror("Error opening output file");
        close(fd1);
        exit(1);
    }

    pid_t child_pid = fork();
    if (child_pid == -1) {
        perror("Error forking");
        close(fd1);
        close(fd2);
        exit(1);
    } else if (child_pid == 0) {
        // Child process
        close(fd1);
        dup2(fd2, STDOUT_FILENO);
        close(fd2);

        execlp("cat", "cat", input_buffer, NULL);
        perror("Error executing cat");
        exit(1);
    } else {
        // Parent process
        close(fd2);
        waitpid(child_pid, NULL, 0);
    }

    return 0;
}