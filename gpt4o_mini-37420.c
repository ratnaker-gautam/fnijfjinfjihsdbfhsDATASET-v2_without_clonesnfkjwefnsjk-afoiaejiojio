//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_NUM_ARGS 100

void parse_input(char *input, char **args) {
    char *token;
    int i = 0;

    token = strtok(input, " \n");
    while (token != NULL) {
        args[i++] = token;
        token = strtok(NULL, " \n");
    }
    args[i] = NULL;  // Null-terminate the arguments for execvp
}

void execute_command(char **args) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Failed to fork");
        return;
    }

    if (pid == 0) {  // Child process
        if (execvp(args[0], args) == -1) {
            perror("Command execution failed");
        }
        exit(EXIT_FAILURE);  // In case execvp fails
    } else {  // Parent process
        waitpid(pid, NULL, 0);  // Wait for child to complete
    }
}

void display_prompt() {
    char cwd[MAX_CMD_LEN];
    getcwd(cwd, sizeof(cwd));
    printf("%s$ ", cwd);  // Display the current directory as prompt
}

int main() {
    char input[MAX_CMD_LEN];
    char *args[MAX_NUM_ARGS];

    printf("Welcome to the Mind-Bending Shell (MBS)\n");
    printf("Type 'exit' to leave the matrix.\n");

    while (1) {
        display_prompt();
        
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("fgets error");
            continue;
        }

        if (strcmp(input, "exit\n") == 0) {
            printf("Leaving the matrix. Goodbye!\n");
            break;
        }

        parse_input(input, args);
        
        if (args[0] != NULL) {  // Check if any command was entered
            execute_command(args);
        }
    }
    
    return 0;
}