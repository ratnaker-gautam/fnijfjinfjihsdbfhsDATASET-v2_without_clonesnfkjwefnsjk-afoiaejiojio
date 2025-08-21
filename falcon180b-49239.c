//Falcon-180B DATASET v1.0 Category: System administration ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>

#define BUFFER_SIZE 1024

void execute_command(char *command) {
    pid_t pid;
    int status;

    pid = fork();

    if (pid == 0) { // child process
        execlp(command, command, NULL);
        exit(EXIT_FAILURE);
    } else if (pid < 0) { // error forking
        perror("fork");
        exit(EXIT_FAILURE);
    } else { // parent process
        waitpid(pid, &status, 0);
    }
}

void list_directory_contents(char *directory) {
    DIR *d;
    struct dirent *dir;

    d = opendir(directory);

    if (d) {
        while ((dir = readdir(d))!= NULL) {
            printf("%s\n", dir->d_name);
        }
        closedir(d);
    } else {
        perror("");
    }
}

void create_file(char *filename) {
    int fd;

    fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0666);

    if (fd == -1) {
        perror("");
    } else {
        close(fd);
    }
}

void delete_file(char *filename) {
    int result;

    result = remove(filename);

    if (result == -1) {
        perror("");
    }
}

int main() {
    char input[BUFFER_SIZE];
    char command[BUFFER_SIZE];

    printf("Enter command: ");
    fgets(input, BUFFER_SIZE, stdin);
    strcpy(command, input);

    if (strcmp(command, "ls") == 0) {
        list_directory_contents(".");
    } else if (strcmp(command, "touch") == 0) {
        strcat(command, " ");
        strcat(command, input + 6);
        create_file(command);
    } else if (strcmp(command, "rm") == 0) {
        strcat(command, " ");
        strcat(command, input + 3);
        delete_file(command);
    } else {
        execute_command(command);
    }

    return 0;
}