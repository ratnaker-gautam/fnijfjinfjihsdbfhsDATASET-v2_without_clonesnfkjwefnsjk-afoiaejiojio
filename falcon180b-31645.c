//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_RESPONSE_LENGTH 200

typedef struct {
    char *name;
    void (*handler)(char *);
} command_t;

void handle_light_on(char *response) {
    printf("Turning on the light.\n");
}

void handle_light_off(char *response) {
    printf("Turning off the light.\n");
}

void handle_temperature(char *response) {
    printf("Current temperature: %s\n", response);
}

command_t commands[] = {
    {"light on", handle_light_on},
    {"light off", handle_light_off},
    {"temperature", handle_temperature}
};

int num_commands = sizeof(commands) / sizeof(command_t);

void execute_command(char *command) {
    int i;
    for (i = 0; i < num_commands; i++) {
        if (strcmp(command, commands[i].name) == 0) {
            commands[i].handler(command);
            return;
        }
    }
    printf("Invalid command.\n");
}

void child_handler(int signum) {
    char response[MAX_RESPONSE_LENGTH];
    memset(response, 0, MAX_RESPONSE_LENGTH);
    read(0, response, MAX_RESPONSE_LENGTH);
    execute_command(response);
}

int main() {
    int fd[2];
    pid_t child_pid;

    if (pipe(fd) == -1) {
        printf("Pipe failed.\n");
        return 1;
    }

    child_pid = fork();

    if (child_pid == -1) {
        printf("Fork failed.\n");
        return 1;
    } else if (child_pid == 0) {
        close(fd[0]);
        dup2(fd[1], STDOUT_FILENO);
        close(fd[1]);
        execlp("python", "python", "smart_home.py", NULL);
        perror("execlp");
        return 1;
    } else {
        close(fd[1]);
        signal(SIGCHLD, child_handler);
        while (1) {
            char input[MAX_COMMAND_LENGTH];
            printf("Enter a command: ");
            fgets(input, MAX_COMMAND_LENGTH, stdin);
            write(fd[0], input, strlen(input));
        }
    }

    return 0;
}