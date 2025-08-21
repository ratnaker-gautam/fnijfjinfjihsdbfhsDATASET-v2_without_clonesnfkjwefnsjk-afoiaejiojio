//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

#define MAX_PROCESSES 50
#define MAX_COMMAND_LENGTH 100
#define MAX_ARGUMENTS 10
#define MAX_ARGS_LENGTH 50
#define MAX_FILENAME_LENGTH 100
#define MAX_ENV_VARIABLES 10
#define MAX_ENV_LENGTH 50

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    char args[MAX_ARGS_LENGTH];
    char env[MAX_ENV_LENGTH];
} Process;

int num_processes;
Process processes[MAX_PROCESSES];

void read_config_file(char *filename) {
    FILE *file;
    char line[MAX_FILENAME_LENGTH];
    char *token;
    int i;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open config file\n");
        exit(1);
    }

    num_processes = 0;
    while (fgets(line, MAX_FILENAME_LENGTH, file)!= NULL) {
        token = strtok(line, " ");
        strcpy(processes[num_processes].command, token);
        i = 0;
        while (i < MAX_ARGS_LENGTH && token!= NULL) {
            strcat(processes[num_processes].args, token);
            strcat(processes[num_processes].args, " ");
            token = strtok(NULL, " ");
            i++;
        }
        processes[num_processes].args[i-1] = '\0';
        strcpy(processes[num_processes].env, "");
        num_processes++;
    }

    fclose(file);
}

int launch_process(int index) {
    pid_t pid;
    int status;
    char *args[MAX_ARGS_LENGTH];
    int i;

    i = 0;
    args[i++] = processes[index].command;
    tokenize(processes[index].args, args+i, MAX_ARGS_LENGTH-i);

    if (processes[index].env[0]!= '\0') {
        putenv(processes[index].env);
    }

    pid = fork();
    if (pid == -1) {
        printf("Error: could not fork process\n");
        return -1;
    } else if (pid == 0) {
        execvp(args[0], args);
        printf("Error: could not exec process\n");
        exit(1);
    } else {
        waitpid(pid, &status, 0);
        return 0;
    }
}

void tokenize(char *string, char *tokens[], int max_tokens) {
    char *token;
    int i;

    token = strtok(string, " ");
    i = 0;
    while (token!= NULL && i < max_tokens) {
        tokens[i] = token;
        token = strtok(NULL, " ");
        i++;
    }
}

int main(int argc, char **argv) {
    char config_filename[MAX_FILENAME_LENGTH];
    int i;

    printf("Enter config file name: ");
    scanf("%s", config_filename);

    read_config_file(config_filename);

    printf("Launching processes...\n");
    for (i = 0; i < num_processes; i++) {
        launch_process(i);
    }

    return 0;
}