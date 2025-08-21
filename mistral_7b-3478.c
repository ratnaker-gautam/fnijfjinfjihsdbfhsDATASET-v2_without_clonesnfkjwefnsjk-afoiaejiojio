//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <time.h>

#define PIPE_NAME "producer_consumer_pipe"
#define BUFFER_SIZE 1024
#define NUM_RANDOM_NUMBERS 10

int main() {
    pid_t producer_pid, consumer_pid;
    int producer_fd, consumer_fd;
    char producer_path[100];
    char consumer_path[100];
    uint64_t random_number;
    char buffer[BUFFER_SIZE];
    int bytes_read;
    uint64_t sum = 0;

    snprintf(producer_path, sizeof(producer_path), "%s.producer", PIPE_NAME);
    snprintf(consumer_path, sizeof(consumer_path), "%s.consumer", PIPE_NAME);

    // Create producer and consumer processes
    producer_pid = fork();
    if (producer_pid == 0) { // Child (Producer)
        // Close parent file descriptor and set it to producer FD
        close(STDOUT_FILENO);
        dup2(fileno(producer_path), STDOUT_FILENO);

        // Create pipe for child-parent communication
        producer_fd = open(producer_path, O_WRONLY);

        // Generate random numbers and write them to the pipe
        for (int i = 0; i < NUM_RANDOM_NUMBERS; i++) {
            random_number = rand() % RAND_MAX;
            write(producer_fd, &random_number, sizeof(random_number));
            printf("Produced random number: %llu\n", random_number);
        }

        // Close producer FD and exit
        close(producer_fd);
        exit(0);
    } else if (producer_pid > 0) { // Parent (Consumer)
        consumer_pid = fork();

        if (consumer_pid == 0) { // Child (Consumer)
            // Close parent file descriptor and set it to consumer FD
            close(STDIN_FILENO);
            dup2(fileno(consumer_path), STDIN_FILENO);

            // Read numbers from the pipe and compute their sum
            for (int i = 0; i < NUM_RANDOM_NUMBERS; i++) {
                read(STDIN_FILENO, &random_number, sizeof(random_number));
                sum += random_number;
            }

            // Close consumer FD and exit
            close(STDIN_FILENO);
            exit(0);
        } else { // Parent (Wait for child processes to finish)
            int status;
            waitpid(producer_pid, &status, 0);
            waitpid(consumer_pid, &status, 0);

            printf("Sum of random numbers: %llu\n", sum);

            // Remove producer and consumer pipes
            unlink(producer_path);
            unlink(consumer_path);

            return 0;
        }
    } else { // Fork failed
        perror("Fork failed");
        exit(1);
    }
}