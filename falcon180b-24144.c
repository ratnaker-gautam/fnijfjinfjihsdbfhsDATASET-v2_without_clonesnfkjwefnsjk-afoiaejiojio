//Falcon-180B DATASET v1.0 Category: System administration ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_ARGUMENTS 10
#define MAX_ARGUMENT_LENGTH 50
#define MAX_PROCESSES 100

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    char arguments[MAX_ARGUMENTS][MAX_ARGUMENT_LENGTH];
    int num_arguments;
} Command;

typedef struct {
    int pid;
    int status;
} Process;

Process processes[MAX_PROCESSES];
int num_processes;

void execute_command(Command command) {
    int i;
    char *args[MAX_ARGUMENTS];
    for (i = 0; i < command.num_arguments; i++) {
        args[i] = command.arguments[i];
    }
    args[command.num_arguments] = NULL;
    pid_t pid = fork();
    if (pid == 0) {
        execvp(command.command, args);
        perror("Error executing command");
        exit(1);
    } else if (pid < 0) {
        perror("Error forking");
        exit(1);
    } else {
        processes[num_processes].pid = pid;
        processes[num_processes].status = 0;
        num_processes++;
    }
}

void print_process_table() {
    printf("PID\tStatus\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%d\n", processes[i].pid, processes[i].status);
    }
}

void wait_for_processes() {
    for (int i = 0; i < num_processes; i++) {
        waitpid(processes[i].pid, NULL, 0);
    }
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    while (true) {
        printf("Enter command: ");
        scanf("%s", input);
        if (strcmp(input, "exit") == 0) {
            break;
        }
        Command command;
        int num_arguments = 0;
        char *token = strtok(input, " ");
        while (token!= NULL) {
            if (num_arguments >= MAX_ARGUMENTS) {
                printf("Error: Too many arguments\n");
                break;
            }
            strcpy(command.arguments[num_arguments], token);
            num_arguments++;
            token = strtok(NULL, " ");
        }
        strcpy(command.command, input);
        command.num_arguments = num_arguments;
        execute_command(command);
    }
    print_process_table();
    wait_for_processes();
    return 0;
}