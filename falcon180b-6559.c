//Falcon-180B DATASET v1.0 Category: System administration ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"

int main() {
    int status;
    char input_buffer[MAX_COMMAND_LENGTH];
    char *arguments[MAX_ARGUMENTS];
    int num_arguments = 0;

    while(1) {
        printf("> ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

        // Remove newline character from input
        input_buffer[strcspn(input_buffer, "\n")] = '\0';

        // Split input into arguments
        char *token = strtok(input_buffer, DELIM);
        while(token!= NULL) {
            arguments[num_arguments] = token;
            num_arguments++;
            if(num_arguments >= MAX_ARGUMENTS) {
                printf("Too many arguments.\n");
                return 1;
            }
            token = strtok(NULL, DELIM);
        }

        pid_t pid = fork();
        if(pid == 0) {
            // Child process
            if(execvp(arguments[0], arguments) == -1) {
                printf("Error executing command.\n");
                return 1;
            }
        } else if(pid < 0) {
            // Error forking
            printf("Error forking.\n");
            return 1;
        } else {
            // Parent process
            do {
                waitpid(pid, &status, WUNTRACED);
            } while(!WIFEXITED(status) &&!WIFSIGNALED(status));
        }

        num_arguments = 0;
    }

    return 0;
}