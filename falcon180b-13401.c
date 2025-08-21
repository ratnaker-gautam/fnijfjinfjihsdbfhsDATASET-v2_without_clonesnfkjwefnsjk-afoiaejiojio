//Falcon-180B DATASET v1.0 Category: System administration ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LINE_SIZE 1024

void execute_command(char *command) {
    pid_t pid;
    int status;

    pid = fork();
    if (pid == -1) {
        fprintf(stderr, "Error: fork failed\n");
        exit(1);
    } else if (pid == 0) {
        if (execlp(command, command, NULL) == -1) {
            fprintf(stderr, "Error: exec failed\n");
            exit(1);
        }
    } else {
        waitpid(pid, &status, 0);
    }
}

int main(int argc, char *argv[]) {
    char input_buffer[MAX_LINE_SIZE];
    char *command;
    char *token;

    while (1) {
        printf("Enter command: ");
        fgets(input_buffer, MAX_LINE_SIZE, stdin);
        input_buffer[strcspn(input_buffer, "\n")] = '\0';

        command = strtok(input_buffer, " ");
        if (command == NULL) {
            continue;
        }

        if (strcmp(command, "exit") == 0) {
            break;
        }

        execute_command(command);
    }

    return 0;
}