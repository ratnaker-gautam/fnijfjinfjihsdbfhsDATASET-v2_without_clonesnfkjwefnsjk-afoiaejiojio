//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: peaceful
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    // Create two pipes
    int read_pipe[2];
    int write_pipe[2];
    pipe(read_pipe);
    pipe(write_pipe);

    // Fork a child process
    pid_t child = fork();

    if (child == 0) {
        // Child process
        close(read_pipe[0]);

        // Read from the write pipe
        char data[10];
        read(write_pipe[1], data, sizeof(data));
        printf("Child received: %s\n", data);

        // Write to the read pipe
        close(write_pipe[1]);
        write(read_pipe[0], "Hello from child", 14);
        close(read_pipe[0]);
        exit(0);
    } else if (child > 0) {
        // Parent process
        close(write_pipe[0]);

        // Read from the read pipe
        char data[10];
        read(read_pipe[1], data, sizeof(data));
        printf("Parent received: %s\n", data);

        // Write to the write pipe
        close(read_pipe[1]);
        write(write_pipe[0], "Hello from parent", 15);
        close(write_pipe[0]);
        exit(0);
    } else {
        // Fork failed
        fprintf(stderr, "Fork failed\n");
        exit(1);
    }

    return 0;
}