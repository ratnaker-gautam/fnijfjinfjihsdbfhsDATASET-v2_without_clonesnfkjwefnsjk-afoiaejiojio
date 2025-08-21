//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " "

char *split(char *str, char delimiter) {
    char *token = strtok(str, delimiter);
    return token;
}

int main(int argc, char **argv) {
    char input[MAX_COMMAND_LENGTH];
    char *command, *arguments[MAX_ARGUMENTS];
    int num_arguments;

    printf("Ada Lovelace Shell\n");

    while(1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        command = split(input, DELIM);

        if(strcmp(command, "exit") == 0) {
            break;
        } else if(strcmp(command, "cd") == 0) {
            if(argc > 1) {
                chdir(argv[1]);
            } else {
                printf("Error: Directory not specified\n");
            }
        } else if(strcmp(command, "ls") == 0) {
            system("ls");
        } else {
            num_arguments = 0;
            while(arguments[num_arguments] = split(NULL, DELIM)) {
                num_arguments++;
                if(num_arguments > MAX_ARGUMENTS) {
                    printf("Error: Too many arguments\n");
                    break;
                }
            }

            pid_t pid = fork();
            if(pid == 0) {
                if(execvp(command, arguments) == -1) {
                    printf("Error: Command not found\n");
                    exit(1);
                }
            } else if(pid < 0) {
                printf("Error: Fork failed\n");
            }
        }
    }

    return 0;
}