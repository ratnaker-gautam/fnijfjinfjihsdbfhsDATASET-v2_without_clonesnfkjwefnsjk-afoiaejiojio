//MISTRAL-7B DATASET v1.0 Category: File Synchronizer ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>

#define FILENAME "syncronized_file.txt"
#define BUFFER_SIZE 1024
#define MAD_SCIENTIST_LAUGH "hahahahahaaa!!! MUWAHAHAHAHA!!!"

int main() {
    pid_t child_pid;
    int fd_parent, fd_child;
    char buffer[BUFFER_SIZE];
    char *message = "Welcome to the mad scientist's file synchronizer lab!";
    char *sync_message = "Synchronizing files... ";

    printf("%s\n", message);

    if (access(FILENAME, F_OK) == 0) {
        printf("%s", sync_message);
        child_pid = fork();

        if (child_pid < 0) {
            perror("Error creating child process");
            exit(EXIT_FAILURE);
        } else if (child_pid > 0) {
            fd_parent = open(FILENAME, O_RDONLY);
            fd_child = open("/dev/tty", O_WRONLY);

            while (read(fd_parent, buffer, BUFFER_SIZE) > 0) {
                write(fd_child, buffer, BUFFER_SIZE);
            }

            close(fd_parent);
            close(fd_child);

            printf("%s\n", sync_message);
            printf("File transfer complete!\n");
            printf("%s\n", MAD_SCIENTIST_LAUGH);
            exit(EXIT_SUCCESS);
        } else {
            fd_child = open(FILENAME, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
            close(STDOUT_FILENO);
            dup2(fd_child, STDOUT_FILENO);

            execlp("cat", "cat", FILENAME, NULL);
            perror("Error executing cat command");
            exit(EXIT_FAILURE);
        }
    } else {
        printf("File not found, creating new one...\n");
        child_pid = fork();

        if (child_pid < 0) {
            perror("Error creating child process");
            exit(EXIT_FAILURE);
        } else if (child_pid > 0) {
            fd_parent = open(FILENAME, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
            fd_child = open("/dev/tty", O_RDONLY);

            write(fd_child, message, strlen(message) + 1);

            close(fd_parent);
            close(fd_child);

            printf("%s\n", MAD_SCIENTIST_LAUGH);
            exit(EXIT_SUCCESS);
        } else {
            execlp("cat", "cat", FILENAME, NULL);
            perror("Error executing cat command");
            exit(EXIT_FAILURE);
        }
    }

    return EXIT_SUCCESS;
}