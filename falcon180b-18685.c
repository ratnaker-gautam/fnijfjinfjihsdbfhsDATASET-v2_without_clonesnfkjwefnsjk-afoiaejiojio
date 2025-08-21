//Falcon-180B DATASET v1.0 Category: System administration ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/types.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"

void execute_command(char *command) {
    pid_t pid;
    int status;

    pid = fork();

    if (pid == 0) {
        // Child process
        char *argv[MAX_ARGUMENTS];
        int argc = 0;

        argv[argc++] = strtok(command, DELIM);

        while ((argv[argc] = strtok(NULL, DELIM))!= NULL) {
            argc++;
        }

        execvp(argv[0], argv);
        perror("execvp");
        exit(1);
    } else if (pid < 0) {
        // Error forking
        perror("fork");
    } else {
        // Parent process
        waitpid(pid, &status, 0);
    }
}

int main() {
    char input_buffer[MAX_COMMAND_LENGTH];

    printf("Surprise! You're now a system administrator.\n");
    printf("Enter commands followed by enter.\n");

    while (fgets(input_buffer, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        input_buffer[strcspn(input_buffer, "\n")] = '\0'; // Remove newline character

        execute_command(input_buffer);
    }

    return 0;
}