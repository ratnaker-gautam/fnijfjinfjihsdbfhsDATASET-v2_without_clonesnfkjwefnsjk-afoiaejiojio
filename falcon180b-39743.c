//Falcon-180B DATASET v1.0 Category: System administration ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " "

int main() {
    char input_buffer[MAX_COMMAND_LENGTH];
    char *command_tokens[MAX_ARGUMENTS];
    int num_tokens;
    pid_t child_pid;
    int status;

    while(1) {
        printf("Enter a command: ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);
        input_buffer[strcspn(input_buffer, "\n")] = '\0'; // Remove newline character

        num_tokens = tokenize(input_buffer, command_tokens);

        if(num_tokens == 0) {
            printf("Invalid command.\n");
            continue;
        }

        child_pid = fork();

        if(child_pid == -1) {
            printf("Fork failed.\n");
            exit(1);
        } else if(child_pid == 0) {
            execvp(command_tokens[0], command_tokens);
            printf("execvp failed.\n");
            exit(1);
        } else {
            waitpid(child_pid, &status, 0);
        }
    }

    return 0;
}

int tokenize(char *input_buffer, char *command_tokens[]) {
    char *token;
    int num_tokens = 0;

    token = strtok(input_buffer, DELIM);
    while(token!= NULL) {
        command_tokens[num_tokens] = token;
        num_tokens++;
        token = strtok(NULL, DELIM);
    }

    return num_tokens;
}