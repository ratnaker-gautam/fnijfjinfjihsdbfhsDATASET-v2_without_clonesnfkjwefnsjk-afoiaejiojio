//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 80

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    int pipe_fd[2];
    pid_t pid;
} command_t;

void execute_command(command_t *command) {
    close(command->pipe_fd[0]); // close read end of pipe
    dup2(command->pipe_fd[1], STDOUT_FILENO); // duplicate write end of pipe to stdout
    close(command->pipe_fd[1]); // close write end of pipe
    execlp("sh", "sh", "-c", command->command, NULL); // execute command using shell
    perror("execlp");
    exit(1);
}

void read_output(int pipe_fd) {
    char buffer[MAX_COMMAND_LENGTH];
    while (read(pipe_fd, buffer, MAX_COMMAND_LENGTH) > 0) {
        printf("%s", buffer);
    }
}

int main() {
    command_t command;
    char input[MAX_COMMAND_LENGTH];

    while (1) {
        printf("Enter command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strncmp(input, "exit", 4) == 0) {
            break;
        }

        command.pid = fork();
        if (command.pid == -1) {
            perror("fork");
            exit(1);
        } else if (command.pid == 0) {
            pipe(command.pipe_fd);
            strcpy(command.command, input);
            execute_command(&command);
        } else {
            waitpid(command.pid, NULL, 0);
            read_output(command.pipe_fd[0]);
        }
    }

    return 0;
}