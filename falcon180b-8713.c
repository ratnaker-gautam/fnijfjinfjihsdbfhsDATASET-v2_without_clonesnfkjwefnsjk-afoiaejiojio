//Falcon-180B DATASET v1.0 Category: System administration ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

#define MAX_COMMAND_LINE_SIZE 1024
#define MAX_ARGUMENTS 100
#define MAX_PROCESSES 10

typedef struct {
    char *command;
    char **arguments;
    int argument_count;
    int background;
    int exit_status;
    pid_t pid;
} Process;

void execute_command(Process *process) {
    if (process->background) {
        printf("Running command '%s' in the background...\n", process->command);
        process->pid = fork();
        if (process->pid == 0) {
            execvp(process->command, process->arguments);
            perror("execvp");
            exit(1);
        }
    } else {
        printf("Running command '%s'...\n", process->command);
        process->pid = fork();
        if (process->pid == 0) {
            execvp(process->command, process->arguments);
            perror("execvp");
            exit(1);
        }
        waitpid(process->pid, &process->exit_status, 0);
        printf("Command '%s' completed with exit status %d.\n", process->command, process->exit_status);
    }
}

void parse_command_line(char *command_line, Process *process) {
    char *token = strtok(command_line, " ");
    process->command = token;

    int argument_count = 0;
    while ((token = strtok(NULL, " "))!= NULL) {
        if (argument_count >= MAX_ARGUMENTS) {
            printf("Error: too many arguments.\n");
            exit(1);
        }
        process->arguments[argument_count] = token;
        argument_count++;
    }
    process->argument_count = argument_count;
}

void run_shell() {
    char input_buffer[MAX_COMMAND_LINE_SIZE];
    Process processes[MAX_PROCESSES];
    int process_count = 0;

    while (1) {
        printf("> ");
        fgets(input_buffer, MAX_COMMAND_LINE_SIZE, stdin);

        char *command_line = strtok(input_buffer, "\n");
        if (command_line == NULL) {
            continue;
        }

        parse_command_line(command_line, &processes[process_count]);
        execute_command(&processes[process_count]);
        process_count++;

        if (process_count >= MAX_PROCESSES) {
            printf("Error: too many processes.\n");
            exit(1);
        }
    }
}

int main() {
    run_shell();
    return 0;
}