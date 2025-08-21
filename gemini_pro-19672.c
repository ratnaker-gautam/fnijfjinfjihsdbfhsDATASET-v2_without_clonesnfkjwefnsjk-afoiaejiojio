//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>

int main()
{
    int fd, status;
    pid_t pid;

    // Create a FIFO (named pipe)
    if (mkfifo("myfifo", 0666) < 0) {
        perror("mkfifo");
        exit(EXIT_FAILURE);
    }

    // Open the FIFO for writing
    if ((fd = open("myfifo", O_WRONLY)) < 0) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    // Create a child process
    if ((pid = fork()) < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    // Child process
    if (pid == 0) {
        // Open the FIFO for reading
        if ((fd = open("myfifo", O_RDONLY)) < 0) {
            perror("open");
            exit(EXIT_FAILURE);
        }

        // Read from the FIFO
        char buf[1024];
        while (read(fd, buf, sizeof(buf)) > 0) {
            printf("Child process received: %s\n", buf);
        }

        // Close the FIFO
        close(fd);
    }
    // Parent process
    else {
        // Write to the FIFO
        char *msg = "Hello from the parent process!\n";
        write(fd, msg, strlen(msg));

        // Close the FIFO
        close(fd);

        // Wait for the child process to terminate
        wait(&status);
    }

    // Unlink the FIFO
    unlink("myfifo");

    return 0;
}