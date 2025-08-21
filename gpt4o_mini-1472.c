//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define SIZE 100
#define MSG_COUNT 5

// Function for the Producer Process
void producer(int write_fd) {
    char *messages[MSG_COUNT] = {
        "Message 1: The journey begins.",
        "Message 2: Adventure awaits.",
        "Message 3: Keep pushing forward.",
        "Message 4: The sky is the limit.",
        "Message 5: Dreams become reality."
    };

    for (int i = 0; i < MSG_COUNT; i++) {
        write(write_fd, messages[i], strlen(messages[i]) + 1);
        printf("[PRODUCER] Sent: %s\n", messages[i]);
        sleep(1);  // Simulate time delay between messages
    }

    // Sending a termination message
    char *end_signal = "END";
    write(write_fd, end_signal, strlen(end_signal) + 1);
}

// Function for the Consumer Process
void consumer(int read_fd) {
    char buffer[SIZE];
    while (1) {
        read(read_fd, buffer, SIZE);
        if (strcmp(buffer, "END") == 0) {
            printf("[CONSUMER] Received termination signal. Exiting...\n");
            break;
        }
        printf("[CONSUMER] Received: %s\n", buffer);
    }
}

int main() {
    int pipe_fd[2];

    // Create the pipe
    if (pipe(pipe_fd) == -1) {
        perror("Pipe creation failed");
        exit(EXIT_FAILURE);
    }

    // Fork the process to create the producer
    pid_t producer_pid = fork();
    if (producer_pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    // If we are in the producer process
    if (producer_pid == 0) {
        close(pipe_fd[0]); // Close unused read end
        producer(pipe_fd[1]);
        close(pipe_fd[1]); // Close write end after sending messages
        exit(EXIT_SUCCESS);
    }

    // Fork the process to create the consumer
    pid_t consumer_pid = fork();
    if (consumer_pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    // If we are in the consumer process
    if (consumer_pid == 0) {
        close(pipe_fd[1]); // Close unused write end
        consumer(pipe_fd[0]);
        close(pipe_fd[0]); // Close read end after consuming messages
        exit(EXIT_SUCCESS);
    }

    // Parent Process
    close(pipe_fd[0]); // Close pipe reading end in parent
    close(pipe_fd[1]); // Close pipe writing end in parent

    // Wait for both child processes to finish
    wait(NULL);
    wait(NULL);

    printf("[PARENT] All processes completed.\n");
    return 0;
}