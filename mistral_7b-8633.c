//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <time.h>

#define PIPE_NAME "/tmp/my_pipe"
#define BUFFER_SIZE 1024
#define NUM_RANDOM_NUMBERS 10

int main() {
    int fd[2], status, i;
    pid_t pid;
    char buffer[BUFFER_SIZE];
    int random_numbers[NUM_RANDOM_NUMBERS];

    // Create a named pipe
    if (pipe(fd) == -1) {
        perror("Pipe failed");
        exit(EXIT_FAILURE);
    }

    if ((pid = fork()) < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    // Parent process (producer)
    if (pid > 0) {
        close(fd[0]); // Close read end of pipe

        srand(time(NULL));

        for (i = 0; i < NUM_RANDOM_NUMBERS; i++) {
            random_numbers[i] = rand() % 100;
            write(fd[1], &random_numbers[i], sizeof(int));
            printf("Produced number: %d\n", random_numbers[i]);
            fflush(stdout);
            usleep(100000); // Sleep for a short time
        }

        close(fd[1]); // Close write end of pipe
        wait(&status); // Wait for child process to finish
        printf("Parent process exited\n");
        exit(EXIT_SUCCESS);
    }

    // Child process (consumer)
    close(fd[1]); // Close write end of pipe

    while (read(fd[0], buffer, BUFFER_SIZE) > 0) {
        int received_number;
        memcpy(&received_number, buffer, sizeof(int));
        printf("Received number: %d\n", received_number);
        fflush(stdout);
    }

    close(fd[0]); // Close read end of pipe
    exit(EXIT_SUCCESS);
}