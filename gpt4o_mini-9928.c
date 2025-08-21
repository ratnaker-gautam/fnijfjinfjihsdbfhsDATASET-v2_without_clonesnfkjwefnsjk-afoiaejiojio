//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT 1024
#define MAX_ARGS 100

void shell_prompt() {
    printf("simple-shell> ");
}

void parse_input(char *input, char **args) {
    char *token = strtok(input, " \n");
    int position = 0;

    while (token != NULL) {
        args[position] = token;
        position++;

        if (position >= MAX_ARGS - 1) {
            fprintf(stderr, "Too many arguments\n");
            break;
        }

        token = strtok(NULL, " \n");
    }
    args[position] = NULL;
}

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    pid = fork();

    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("simple-shell");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        perror("simple-shell");
    } else {
        // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void list_directory() {
    system("ls");
}

void change_directory(char *path) {
    if (chdir(path) != 0) {
        perror("simple-shell");
    }
}

void print_help() {
    printf("Simple Shell Commands:\n");
    printf("  exit        - Exit the shell\n");
    printf("  help        - Show this help message\n");
    printf("  ls          - List directory contents\n");
    printf("  cd <path>   - Change directory\n");
}

int main() {
    char input[MAX_INPUT];
    char *args[MAX_ARGS];
    int running = 1;

    while (running) {
        shell_prompt();
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break; // Exit on EOF
        }

        parse_input(input, args);

        if (args[0] == NULL) {
            continue; // No command entered
        }

        if (strcmp(args[0], "exit") == 0) {
            running = 0;
        } else if (strcmp(args[0], "help") == 0) {
            print_help();
        } else if (strcmp(args[0], "ls") == 0) {
            list_directory();
        } else if (strcmp(args[0], "cd") == 0) {
            if (args[1] == NULL) {
                fprintf(stderr, "simple-shell: cd: missing argument\n");
            } else {
                change_directory(args[1]);
            }
        } else {
            execute_command(args);
        }
    }

    return 0;
}