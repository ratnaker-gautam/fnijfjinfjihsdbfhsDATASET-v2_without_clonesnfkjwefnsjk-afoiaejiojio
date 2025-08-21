//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#define MAX_SIZE 1024

// Function to create a named pipe
int create_pipe(char *name) {
    int fd;
    if ((fd = mkfifo(name, 0666)) < 0) {
        perror("mkfifo");
        return -1;
    }
    return fd;
}

// Function to read from a named pipe
void read_from_pipe(int fd) {
    char buffer[MAX_SIZE];
    while (read(fd, buffer, MAX_SIZE) > 0) {
        printf("%s", buffer);
    }
}

// Function to write to a named pipe
void write_to_pipe(int fd) {
    char input[MAX_SIZE];
    while (fgets(input, MAX_SIZE, stdin)!= NULL) {
        write(fd, input, strlen(input));
    }
}

int main() {
    char pipe_name[20] = "my_pipe";
    int read_fd, write_fd;

    // Create the named pipe
    if ((read_fd = create_pipe(pipe_name)) < 0) {
        return -1;
    }

    // Fork a child process to write to the pipe
    if (fork() == 0) {
        close(read_fd);
        write_to_pipe(write_fd);
        close(write_fd);
        exit(0);
    }

    // Close the write end of the pipe in the parent process
    close(write_fd);

    // Read from the pipe in the parent process
    read_from_pipe(read_fd);

    // Close the read end of the pipe
    close(read_fd);

    return 0;
}