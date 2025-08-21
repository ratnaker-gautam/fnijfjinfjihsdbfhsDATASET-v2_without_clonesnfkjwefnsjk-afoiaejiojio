//GEMINI-pro DATASET v1.0 Category: System administration ; Style: Linus Torvalds
// Linus Torvalds-style C System Administration Example Program

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

int main(void)
{
    // Open a file for writing
    int fd = open("test.txt", O_WRONLY | O_CREAT, 0644);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    // Write some data to the file
    const char *data = "Hello, world!\n";
    if (write(fd, data, strlen(data)) == -1) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    // Close the file
    if (close(fd) == -1) {
        perror("close");
        exit(EXIT_FAILURE);
    }

    // Fork a child process
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    // The child process executes the "ls" command
    if (pid == 0) {
        if (execlp("ls", "ls", "-l", NULL) == -1) {
            perror("execlp");
            exit(EXIT_FAILURE);
        }
    }

    // The parent process waits for the child process to complete
    int status;
    if (wait(&status) == -1) {
        perror("wait");
        exit(EXIT_FAILURE);
    }

    // Check the exit status of the child process
    if (WIFEXITED(status)) {
        printf("Child process exited with status %d\n", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
        printf("Child process was terminated by signal %d\n", WTERMSIG(status));
    }

    return EXIT_SUCCESS;
}