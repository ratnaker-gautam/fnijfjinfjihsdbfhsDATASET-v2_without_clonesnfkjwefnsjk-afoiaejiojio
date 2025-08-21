//Falcon-180B DATASET v1.0 Category: System administration ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " "

typedef struct command {
    char *name;
    char *arguments[MAX_ARGUMENTS];
    int num_arguments;
} Command;

int main() {
    char input[MAX_COMMAND_LENGTH];
    Command command;

    printf("Welcome to the simple shell!\n");
    while(1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0'; // Remove newline character

        command.num_arguments = 0;
        char *token = strtok(input, DELIM);
        while(token!= NULL) {
            if(command.num_arguments >= MAX_ARGUMENTS) {
                printf("Error: Too many arguments.\n");
                break;
            }
            command.arguments[command.num_arguments] = token;
            command.num_arguments++;
            token = strtok(NULL, DELIM);
        }
        command.name = command.arguments[0];

        pid_t pid = fork();
        if(pid == -1) {
            printf("Error: Fork failed.\n");
        } else if(pid == 0) {
            if(execvp(command.name, command.arguments) == -1) {
                printf("Error: Command not found.\n");
            }
        } else {
            int status;
            waitpid(pid, &status, 0);
        }
    }

    return 0;
}