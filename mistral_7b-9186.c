//MISTRAL-7B DATASET v1.0 Category: System administration ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LINE_SIZE 1024
#define LOG_FILE "/var/log/grateful_sysadmin.log"

int main(void) {
    pid_t child_pid;
    char *args[] = {"echo", "I'm here to help you, beautiful server!", NULL};

    // Create a log file with read, write and execute permissions for sysadmin user
    umask(0002);
    int fd = open(LOG_FILE, O_CREAT | O_WRONLY | O_APPEND, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd == -1) {
        perror("Error creating log file");
        exit(EXIT_FAILURE);
    }

    // Write a message to the log file
    char log_message[MAX_LINE_SIZE];
    strftime(log_message, MAX_LINE_SIZE, "%Y-%m-%d %H:%M:%S", localtime(NULL));
    fprintf(stderr, "%s: Starting the magic...\n", log_message);
    fprintf(fd, "%s: Starting the magic...\n", log_message);

    child_pid = fork();

    if (child_pid < 0) {
        perror("Error forking process");
        exit(EXIT_FAILURE);
    } else if (child_pid > 0) {
        // Parent process
        close(fd);
        waitpid(child_pid, NULL, 0);
        fprintf(stderr, "%s: Magic done! Kids are sleeping now.\n", log_message);
        fprintf(fd, "%s: Magic done! Kids are sleeping now.\n", log_message);
    } else {
        // Child process
        close(fd);
        execvp(args[0], args);
        perror("Error executing command");
        exit(EXIT_FAILURE);
    }

    return EXIT_SUCCESS;
}