//Falcon2-11B DATASET v1.0 Category: System event logger ; Style: Cyberpunk
// This is a unique C System event logger program in a Cyberpunk style
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>

void handle_signal(int sig) {
    // Handle SIGINT
    if (sig == SIGINT) {
        printf("\nReceived SIGINT\n");
        exit(0);
    }
}

int main() {
    int fd;
    char buffer[1024];
    pid_t pid;
    int status;

    // Open a log file
    fd = open("event_log.txt", O_CREAT | O_WRONLY | O_APPEND, 0644);
    if (fd == -1) {
        perror("Error opening log file");
        exit(1);
    }

    pid = getpid();
    sprintf(buffer, "PID %d started\n", pid);
    write(fd, buffer, strlen(buffer));

    // Spawn a child process
    pid = fork();
    if (pid == -1) {
        perror("Error forking");
        exit(1);
    } else if (pid == 0) {
        // Child process
        sleep(5);
        sprintf(buffer, "PID %d finished\n", pid);
        write(fd, buffer, strlen(buffer));
        exit(0);
    } else {
        // Parent process
        waitpid(pid, &status, 0);
        sprintf(buffer, "PID %d exited with status %d\n", pid, status);
        write(fd, buffer, strlen(buffer));
    }

    // Close the log file
    close(fd);

    return 0;
}