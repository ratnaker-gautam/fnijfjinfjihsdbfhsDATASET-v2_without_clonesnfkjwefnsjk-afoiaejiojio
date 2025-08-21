//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"

// Function prototypes
char *get_token(char *line);
int execute_command(char **args);
void loop(void);

int main(void) {
    char input[MAX_COMMAND_LENGTH];
    loop();
    return 0;
}

char *get_token(char *line) {
    char *token = strtok(line, DELIM);
    while (token!= NULL) {
        printf("%s ", token);
        token = strtok(NULL, DELIM);
    }
    printf("\n");
    return line;
}

int execute_command(char **args) {
    if (args[0] == NULL)
        return 1;

    pid_t pid;
    int status;

    switch (args[0][0]) {
        case '.' : // execute a shell script
            if (args[0][1]!= '/') {
                fprintf(stderr, "Error: Shell scripts must start with /.\n");
                return 1;
            }
            return system(args[0]);
        case '/' : // change directory
            if (chdir(args[0])!= 0) {
                perror("Error");
                return 1;
            }
            break;
        default : // run an executable
            pid = fork();

            if (pid == 0) { // child process
                execvp(args[0], args);
                perror("Error");
                return 1;
            } else if (pid < 0) { // error forking
                perror("Error");
                return 1;
            } else { // parent process
                waitpid(pid, &status, 0);
            }
            break;
    }

    return 0;
}

void loop(void) {
    char input[MAX_COMMAND_LENGTH];

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        char **args = malloc(1024 * sizeof(char*));
        int argc = 0;

        char *line = input;
        char *token = strtok(line, DELIM);

        while (token!= NULL) {
            args[argc++] = token;
            token = strtok(NULL, DELIM);
        }
        args[argc] = NULL;

        execute_command(args);

        free(args);
    }
}