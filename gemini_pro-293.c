//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>

#define LOG_FILE "/tmp/my_log.txt"

int main()
{
    // Create a log file
    int fd = open(LOG_FILE, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd < 0)
    {
        perror("open");
        exit(EXIT_FAILURE);
    }

    // Get the current time
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);

    // Write a header to the log file
    dprintf(fd, "Log file created on %s", asctime(tm));

    // Register a signal handler for SIGCHLD
    struct sigaction sa;
    sa.sa_handler = SIG_IGN;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    if (sigaction(SIGCHLD, &sa, NULL) < 0)
    {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }

    // Fork a child process
    pid_t pid = fork();
    if (pid < 0)
    {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    // Child process
    if (pid == 0)
    {
        // Do something that will generate an event
        sleep(5);
        dprintf(fd, "Child process: Doing something important.\n");
        exit(EXIT_SUCCESS);
    }

    // Parent process
    else
    {
        // Wait for the child process to exit
        int status;
        wait(&status);

        // Log the event
        dprintf(fd, "Parent process: Child process exited with status %d.\n", status);
    }

    // Close the log file
    close(fd);

    return EXIT_SUCCESS;
}