//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

// Custom command definitions
#define CMD_ECHO "echo"
#define CMD_CAT "cat"
#define CMD_LS "ls"

// Built-in commands
void echo(char *args[]) {
    for (int i = 1; args[i] != NULL; i++) {
        printf("%s ", args[i]);
    }
    printf("\n");
}

void cat(char *args[]) {
    if (args[1] == NULL) {
        printf("Usage: cat <file>\n");
        return;
    }

    FILE *file = fopen(args[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", args[1]);
        return;
    }

    char buffer[256];
    while (fgets(buffer, 256, file)) {
        printf("%s", buffer);
    }

    fclose(file);
}

void ls(char *args[]) {
    char *argv[] = {"ls", "-l", NULL};
    execvp("ls", argv);
}

// Main shell loop
int main() {
    char *line = NULL;
    size_t len = 0;
    ssize_t nread;

    while (1) {
        printf("cyber> ");
        nread = getline(&line, &len, stdin);
        if (nread == -1) {
            break;
        }

        char *args[10];
        int argc = 0;
        char *token = strtok(line, " ");
        while (token != NULL) {
            args[argc++] = token;
            token = strtok(NULL, " ");
        }
        args[argc] = NULL;

        if (argc == 0) {
            continue;
        }

        if (strcmp(args[0], CMD_ECHO) == 0) {
            echo(args);
        } else if (strcmp(args[0], CMD_CAT) == 0) {
            cat(args);
        } else if (strcmp(args[0], CMD_LS) == 0) {
            ls(args);
        } else {
            pid_t pid = fork();
            if (pid == 0) {
                execvp(args[0], args);
                exit(1);
            } else {
                waitpid(pid, NULL, 0);
            }
        }
    }

    if (line) {
        free(line);
    }

    return 0;
}