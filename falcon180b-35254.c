//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHILDREN 10
#define MAX_COMMAND_LENGTH 100

typedef struct {
    char *command;
    int pid;
    int status;
} Child;

int num_children = 0;
Child children[MAX_CHILDREN];

void execute_command(char *command) {
    char **args = malloc(sizeof(char *));
    args[0] = strdup(command);
    pid_t pid = fork();
    if (pid == -1) {
        fprintf(stderr, "Error: could not fork\n");
        exit(1);
    } else if (pid == 0) {
        execvp(args[0], args);
        fprintf(stderr, "Error: could not execute command\n");
        exit(1);
    } else {
        int status;
        waitpid(pid, &status, 0);
        for (int i = 0; i < num_children; i++) {
            if (children[i].pid == pid) {
                children[i].status = status;
                break;
            }
        }
    }
}

void print_children() {
    printf("PID\tCommand\tStatus\n");
    for (int i = 0; i < num_children; i++) {
        printf("%d\t%s\t%d\n", children[i].pid, children[i].command, children[i].status);
    }
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';
        if (strcmp(input, "exit") == 0) {
            break;
        } else if (strcmp(input, "ps") == 0) {
            print_children();
        } else {
            execute_command(input);
        }
    }
    return 0;
}