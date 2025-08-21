//Falcon-180B DATASET v1.0 Category: System administration ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>
#include <sys/wait.h>
#include <errno.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGS 10

char *args[MAX_ARGS];
int num_args;

void execute_command(char *command) {
    pid_t pid;
    int status;
    int i;

    num_args = 0;
    args[num_args] = strtok(command, " ");
    while (args[num_args]!= NULL && num_args < MAX_ARGS) {
        num_args++;
        args[num_args] = strtok(NULL, " ");
    }

    pid = fork();
    if (pid == 0) {
        execvp(args[0], args);
        perror("execvp");
        exit(1);
    } else if (pid < 0) {
        perror("fork");
        exit(1);
    } else {
        waitpid(pid, &status, 0);
    }
}

void list_directory(char *path) {
    DIR *dir;
    struct dirent *ent;

    dir = opendir(path);
    if (dir == NULL) {
        perror("opendir");
        exit(1);
    }

    while ((ent = readdir(dir))!= NULL) {
        printf("%s\n", ent->d_name);
    }

    closedir(dir);
}

void create_file(char *path) {
    int fd;

    fd = open(path, O_CREAT | O_WRONLY, S_IRUSR | S_IWUSR);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    close(fd);
}

void delete_file(char *path) {
    int fd;

    fd = open(path, O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    close(fd);
    remove(path);
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    char *token;

    while (1) {
        printf("> ");
        if (fgets(input, MAX_COMMAND_LENGTH, stdin) == NULL) {
            perror("fgets");
            exit(1);
        }

        token = strtok(input, "\n");
        if (token == NULL) {
            continue;
        }

        execute_command(token);
    }

    return 0;
}