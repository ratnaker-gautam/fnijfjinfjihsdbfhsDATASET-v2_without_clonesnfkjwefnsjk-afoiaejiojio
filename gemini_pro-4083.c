//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    int fd, pid;
    struct stat sb;
    char *p;

    // Open the file for reading
    fd = open("file", O_RDONLY);
    if (fd == -1) {
        perror("Could not open file");
        exit(1);
    }

    // Get the file size
    if (fstat(fd, &sb) == -1) {
        perror("Could not get file size");
        exit(1);
    }

    // Map the file into memory
    p = (char *)mmap(NULL, sb.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (p == MAP_FAILED) {
        perror("Could not map file into memory");
        exit(1);
    }

    // Create a child process
    pid = fork();
    if (pid == -1) {
        perror("Could not create child process");
        exit(1);
    }

    // Child process
    if (pid == 0) {
        // Read the file from memory
        printf("%s", p);
        exit(0);
    }

    // Parent process
    else {
        // Wait for the child process to finish
        waitpid(pid, NULL, 0);

        // Unmap the file from memory
        munmap(p, sb.st_size);

        // Close the file
        close(fd);
    }

    return 0;
}