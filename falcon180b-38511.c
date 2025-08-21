//Falcon-180B DATASET v1.0 Category: System administration ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGS 10

char *split(char *str, char delimiter) {
    char *token = strtok(str, delimiter);
    return token;
}

void execute_command(char **args) {
    pid_t pid;
    int status;

    if (args[0] == NULL) {
        printf("Error: command not found.\n");
        return;
    }

    pid = fork();

    if (pid == 0) {
        execvp(args[0], args);
        printf("Error: %s not found.\n", args[0]);
        exit(1);
    } else if (pid < 0) {
        printf("Error: fork failed.\n");
    } else {
        waitpid(pid, &status, 0);
    }
}

void list_files(char *path) {
    DIR *dir;
    struct dirent *ent;

    dir = opendir(path);

    if (dir!= NULL) {
        while ((ent = readdir(dir))!= NULL) {
            printf("%s\n", ent->d_name);
        }
        closedir(dir);
    } else {
        printf("Error: could not open directory.\n");
    }
}

int main(int argc, char *argv[]) {
    char input[MAX_COMMAND_LENGTH];
    char *args[MAX_ARGS];
    int num_args;

    printf("Enter commands separated by newlines.\n");

    while (fgets(input, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        input[strcspn(input, "\n")] = '\0';

        num_args = 0;
        args[num_args] = strtok(input, " ");

        while (args[num_args]!= NULL) {
            num_args++;
            args[num_args] = strtok(NULL, " ");
        }

        if (num_args == 0) {
            continue;
        }

        if (strcmp(args[0], "exit") == 0) {
            break;
        } else if (strcmp(args[0], "ls") == 0) {
            list_files(args[1]);
        } else {
            execute_command(args);
        }
    }

    return 0;
}