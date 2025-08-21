//GEMINI-pro DATASET v1.0 Category: System administration ; Style: automated
#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
    // Open a file for writing
    int fd = open("test.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // Write some data to the file
    const char *data = "Hello, world!\n";
    ssize_t bytes_written = write(fd, data, strlen(data));
    if (bytes_written == -1) {
        perror("write");
        exit(1);
    }

    // Close the file
    if (close(fd) == -1) {
        perror("close");
        exit(1);
    }

    // Get the current working directory
    char cwd[1024];
    if (getcwd(cwd, sizeof(cwd)) == NULL) {
        perror("getcwd");
        exit(1);
    }

    // Print the current working directory
    printf("Current working directory: %s\n", cwd);

    // Get the user's home directory
    const char *homedir = getenv("HOME");
    if (homedir == NULL) {
        perror("getenv");
        exit(1);
    }

    // Print the user's home directory
    printf("User's home directory: %s\n", homedir);

    // Set the environment variable FOO to BAR
    if (setenv("FOO", "BAR", 1) == -1) {
        perror("setenv");
        exit(1);
    }

    // Print the value of the environment variable FOO
    printf("Value of the environment variable FOO: %s\n", getenv("FOO"));

    return 0;
}