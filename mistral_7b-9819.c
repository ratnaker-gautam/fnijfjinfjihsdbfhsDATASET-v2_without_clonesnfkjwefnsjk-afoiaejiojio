//MISTRAL-7B DATASET v1.0 Category: System process viewer ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <termios.h>

#define TAB_SIZE 8

void clear_screen() {
    printf("\033[H\033[2J");
}

int main() {
    clear_screen();

    pid_t pid;
    int status;
    char cmd[100];
    int fd[2];
    struct termios old, new;

    // Redirect stdout to a pipe for capturing the process list output
    if (pipe(fd) < 0) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    // Save current terminal settings
    tcgetattr(STDOUT_FILENO, &old);

    // Set terminal settings for raw mode
    new = old;
    new.c_lflag &= ~(ICANON | ECHO);

    // Apply new terminal settings
    tcsetattr(STDOUT_FILENO, TCSANOW, &new);

    // Run 'ps' command with the pipe as its stdout
    snprintf(cmd, sizeof(cmd), "ps -Awwx --no-headers -- Foster | awk '{printf(\"%s%8s %-15s %-15s %s\\n\", \"\\033[31m\", $2, $8, $13, \"\\033[m\")}'", "");
    pid = fork();

    if (pid < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) { // Parent process
        // Read the process list from the pipe
        char buffer[1024];
        int bytes_read;

        while ((bytes_read = read(fd[0], buffer, sizeof(buffer) - 1)) > 0) {
            buffer[bytes_read] = '\0';
            printf("%s", buffer);
            fflush(stdout);
        }

        close(fd[0]);
        close(fd[1]);

        // Restore terminal settings
        tcsetattr(STDOUT_FILENO, TCSANOW, &old);

        waitpid(pid, &status, 0);
    } else { // Child process
        // Redirect stdout to the pipe
        close(fd[0]);
        dup2(fd[1], STDOUT_FILENO);

        // Execute the 'ps' command
        execlp("/bin/sh", "sh", "-c", cmd, NULL);

        perror("execlp");
        exit(EXIT_FAILURE);
    }

    return EXIT_SUCCESS;
}