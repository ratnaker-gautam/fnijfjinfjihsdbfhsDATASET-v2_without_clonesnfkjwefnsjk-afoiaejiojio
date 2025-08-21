//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>

#define BUFFER_SIZE 10
#define NUM_INTEGERS 25

void producer(int write_fd) {
    for(int i = 0; i < NUM_INTEGERS; i++) {
        int number = rand() % 100; // Random number between 0 and 99
        write(write_fd, &number, sizeof(number));
        printf("Produced: %d\n", number);
        sleep(1); // Simulating time delay for producing
    }
    close(write_fd); // Close write end after finishing
}

void consumer(int read_fd) {
    int number;
    while(read(read_fd, &number, sizeof(number)) > 0) {
        printf("Consumed: %d\n", number); 
        sleep(2); // Simulating time delay for consuming
    }
    close(read_fd); // Close read end when done
}

int main() {
    int pipe_fd[2];
    
    // Create a pipe
    if (pipe(pipe_fd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }
    
    pid_t pid = fork(); // Fork process

    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) { // Parent process is producer
        close(pipe_fd[0]); // Close unused read end
        srand(time(NULL)); // Seed for random number generation
        producer(pipe_fd[1]);
        wait(NULL); // Wait for child process to finish
    } else { // Child process is consumer
        close(pipe_fd[1]); // Close unused write end
        consumer(pipe_fd[0]);
    }

    return 0;
}