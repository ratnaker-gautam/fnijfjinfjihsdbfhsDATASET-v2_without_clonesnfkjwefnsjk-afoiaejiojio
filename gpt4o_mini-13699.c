//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <wait.h>
#include <string.h>

#define BUFFER_SIZE 128

void child_process_count(int write_fd) {
    close(write_fd); // Close unused write end of the pipe
    char buffer[BUFFER_SIZE];
    int count = 0, num;

    // Count numbers until EOF
    while (read(STDIN_FILENO, buffer, sizeof(buffer)) > 0) {
        num = atoi(buffer);
        if (num > 0) {
            count++;
        }
    }

    // Send count back to parent
    write(write_fd, &count, sizeof(count));
    close(write_fd);
    exit(0); // Exit child process
}

void child_process_average(int read_fd) {
    close(read_fd); // Close unused read end of the pipe
    char buffer[BUFFER_SIZE];
    int total = 0, count = 0, num;

    // Read numbers from pipe and compute average
    while (read(read_fd, buffer, sizeof(buffer)) > 0) {
        num = atoi(buffer);
        if (num > 0) {
            total += num;
            count++;
        }
    }

    // Compute and print average
    if (count > 0) {
        double average = (double)total / count;
        printf("Average of numbers: %.2f\n", average);
    } else {
        printf("No numbers entered.\n");
    }

    close(read_fd);
    exit(0); // Exit child process
}

int main() {
    int pipe_count[2];
    int pipe_average[2];

    // Create pipes
    if (pipe(pipe_count) == -1 || pipe(pipe_average) == -1) {
        perror("Failed to create pipes");
        exit(EXIT_FAILURE);
    }

    pid_t count_pid = fork();
    if (count_pid == -1) {
        perror("Failed to fork for counting process");
        exit(EXIT_FAILURE);
    } else if (count_pid == 0) {
        child_process_count(pipe_count[1]); // Count process
    }

    pid_t average_pid = fork();
    if (average_pid == -1) {
        perror("Failed to fork for average process");
        exit(EXIT_FAILURE);
    } else if (average_pid == 0) {
        child_process_average(pipe_average[0]); // Average process
    }

    // Parent process
    close(pipe_count[1]); // Close unused write end of count pipe
    close(pipe_average[0]); // Close unused read end of average pipe

    char buffer[BUFFER_SIZE];
    
    // Read input and write to both pipes
    printf("Enter numbers (EOF to end):\n");
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        write(pipe_average[1], buffer, strlen(buffer)); // Send to average process
    }

    // Close pipe ends after writing
    close(pipe_average[1]);

    // Wait for child processes to finish
    int count_result;
    waitpid(count_pid, NULL, 0); // Wait for counting process
    read(pipe_count[0], &count_result, sizeof(count_result)); // Read count result from pipe
    close(pipe_count[0]); // Close read end of count pipe

    printf("Count of positive numbers: %d\n", count_result);

    // Wait for average process
    waitpid(average_pid, NULL, 0);

    return 0; // Exit program
}