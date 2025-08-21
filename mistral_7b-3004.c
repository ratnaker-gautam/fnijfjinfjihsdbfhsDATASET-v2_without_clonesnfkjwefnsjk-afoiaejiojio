//MISTRAL-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_INPUT 1024
#define MAX_NUM_ARGS 64
#define MAX_CMD_LEN 256

char *args[MAX_NUM_ARGS];
char input[MAX_INPUT];
char *token;
int status;

void parse_input(char *line)
{
    char *token;
    char *delim = " ";
    int i = 0;

    token = strtok(line, delim);
    while (token != NULL) {
        args[i] = token;
        i++;
        token = strtok(NULL, delim);
    }
    args[i] = NULL;
}

void execute_command()
{
    pid_t pid;
    int stat_loc;

    pid = fork();

    if (pid == 0) { // child process
        if (execvp(args[0], args) < 0) {
            perror("Error executing command");
            exit(1);
        }
    } else if (pid > 0) { // parent process
        waitpid(pid, &stat_loc, 0);
        status = WEXITSTATUS(stat_loc);
    } else { // error forking
        perror("Error forking process");
        exit(1);
    }
}

void handle_input()
{
    int c;
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    while ((read = getline(&line, &len, stdin)) != -1) {
        input[read - 1] = '\0';
        strcpy(input, line);

        parse_input(input);
        if (strcmp(args[0], "exit") == 0) {
            exit(status);
        }
        execute_command();
        bzero(input, MAX_INPUT);
    }

    if (line) {
        free(line);
    }
}

int main()
{
    signal(SIGINT, SIG_IGN);

    printf("mysh %s\n", getenv("USER"));
    handle_input();

    return 0;
}