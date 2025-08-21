//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_NUM_TOKENS 100

void print_prompt() {
    printf("my_shell> ");
    fflush(stdout);
}

void parse_command(char *input, char **tokens) {
    char *token = strtok(input, " \n");
    int i = 0;
    while (token != NULL && i < MAX_NUM_TOKENS - 1) {
        tokens[i++] = token;
        token = strtok(NULL, " \n");
    }
    tokens[i] = NULL;
}

void execute_command(char **tokens) {
    pid_t pid, wpid;
    int status;

    if ((pid = fork()) == 0) {
        // Child process
        if (execvp(tokens[0], tokens) == -1) {
            perror("my_shell");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        perror("my_shell");
    } else {
        // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void change_directory(char **tokens) {
    if (tokens[1] == NULL) {
        fprintf(stderr, "my_shell: cd: missing argument\n");
    } else if (chdir(tokens[1]) != 0) {
        perror("my_shell");
    }
}

void execute_shell_command(char **tokens) {
    if (strcmp(tokens[0], "cd") == 0) {
        change_directory(tokens);
    } else if (strcmp(tokens[0], "exit") == 0) {
        exit(0);
    } else {
        execute_command(tokens);
    }
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    char *tokens[MAX_NUM_TOKENS];

    while (1) {
        print_prompt();
        
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break; // Exit on EOF
        }
        
        parse_command(input, tokens);
        if (tokens[0] != NULL) {
            execute_shell_command(tokens);
        }
    }

    return 0;
}