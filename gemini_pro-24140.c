//GEMINI-pro DATASET v1.0 Category: System administration ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>

int main() {
    // Fork a child process.
    pid_t child_pid = fork();

    if (child_pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }

    // In the child process, write to a file.
    if (child_pid == 0) {
        FILE *fp = fopen("output.txt", "w");
        if (fp == NULL) {
            perror("fopen");
            return EXIT_FAILURE;
        }

        fprintf(fp, "Hello from the child process!\n");
        fclose(fp);

        // Sleep for 5 seconds to allow the parent process to read the file.
        sleep(5);

        // Exit the child process.
        exit(EXIT_SUCCESS);
    }

    // In the parent process, wait for the child process to exit.
    int status;
    waitpid(child_pid, &status, 0);

    // Read from the file written by the child process.
    FILE *fp = fopen("output.txt", "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        printf("%s", buffer);
    }
    fclose(fp);

    // Exit the parent process.
    return EXIT_SUCCESS;
}