//Falcon-180B DATASET v1.0 Category: System administration ; Style: introspective
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/stat.h>
#include<fcntl.h>
#include<sys/wait.h>

#define MAXLINE 1024

void execute_command(char* input) {
    pid_t pid;
    int status;
    char *args[MAXLINE];
    int i = 0;

    args[i++] = input;
    args[i] = NULL;

    if ((pid = fork()) == 0) { // child process
        execvp(args[0], args);
        perror("execvp");
        exit(EXIT_FAILURE);
    } else if (pid == -1) { // error
        perror("fork");
        exit(EXIT_FAILURE);
    } else { // parent process
        waitpid(pid, &status, 0);
    }
}

void process_input(char* input) {
    char* command = strtok(input, " ");
    if (command == NULL) {
        return;
    }

    if (strcmp(command, "exit") == 0) {
        exit(EXIT_SUCCESS);
    } else {
        execute_command(input);
    }
}

int main() {
    char input[MAXLINE];

    while (1) {
        printf("> ");
        fgets(input, MAXLINE, stdin);
        input[strcspn(input, "\n")] = '\0';
        process_input(input);
    }

    return 0;
}