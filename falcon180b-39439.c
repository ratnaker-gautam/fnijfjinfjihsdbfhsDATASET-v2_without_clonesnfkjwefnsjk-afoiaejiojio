//Falcon-180B DATASET v1.0 Category: System administration ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"

void execute_command(char *command) {
    pid_t pid;
    int status;
    char *argv[MAX_ARGUMENTS];

    argv[0] = strtok(command, DELIM);
    int argc = 1;

    while ((argv[argc] = strtok(NULL, DELIM))) {
        argc++;

        if (argc >= MAX_ARGUMENTS) {
            fprintf(stderr, "Too many arguments.\n");
            return;
        }
    }

    pid = fork();

    if (pid == 0) {
        execvp(argv[0], argv);
        perror("execvp");
        exit(1);
    } else if (pid < 0) {
        perror("fork");
        exit(1);
    } else {
        waitpid(pid, &status, 0);
    }
}

void loop(void) {
    char input[MAX_COMMAND_LENGTH];

    printf("> ");
    fgets(input, MAX_COMMAND_LENGTH, stdin);

    input[strcspn(input, "\n")] = '\0';
    execute_command(input);
}

int main(void) {
    setvbuf(stdin, NULL, _IONBF, 0);
    setvbuf(stdout, NULL, _IONBF, 0);
    setvbuf(stderr, NULL, _IONBF, 0);

    loop();

    return 0;
}