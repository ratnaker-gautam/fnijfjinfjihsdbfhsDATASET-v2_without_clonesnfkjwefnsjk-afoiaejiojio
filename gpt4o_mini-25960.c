//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <mqueue.h>
#include <signal.h>

#define MAX_SIZE 1024
#define QUEUE_NAME "/fibonacci_queue"

// Function to create a message queue
void create_queue() {
    mqd_t mq = mq_open(QUEUE_NAME, O_CREAT | O_RDWR, 0644, NULL);
    if (mq == (mqd_t)-1) {
        perror("Error creating message queue");
        exit(EXIT_FAILURE);
    }
    mq_close(mq);
}

// Function to send Fibonacci numbers to the queue
void fibonacci_server() {
    mqd_t mq = mq_open(QUEUE_NAME, O_WRONLY);
    if (mq == (mqd_t)-1) {
        perror("Error opening message queue for writing");
        exit(EXIT_FAILURE);
    }

    int n1 = 0, n2 = 1, n3, i, count = 10;
    char message[MAX_SIZE];

    for (i = 0; i < count; i++) {
        if (i <= 1) {
            n3 = i;
        } else {
            n3 = n1 + n2;
            n1 = n2;
            n2 = n3;
        }

        snprintf(message, sizeof(message), "Fibonacci number %d: %d\n", i, n3);
        if (mq_send(mq, message, sizeof(message), 0) == -1) {
            perror("Error sending message");
            exit(EXIT_FAILURE);
        }
        sleep(1);  // Slow down the sending for demonstration purposes
    }

    mq_close(mq);
}

// Function to receive messages from the queue
void fibonacci_client() {
    mqd_t mq = mq_open(QUEUE_NAME, O_RDONLY);
    if (mq == (mqd_t)-1) {
        perror("Error opening message queue for reading");
        exit(EXIT_FAILURE);
    }

    char message[MAX_SIZE];
    for (int i = 0; i < 10; i++) {
        ssize_t bytes_read = mq_receive(mq, message, sizeof(message), NULL);
        if (bytes_read == -1) {
            perror("Error receiving message");
            exit(EXIT_FAILURE);
        }
        printf("%s", message);
    }

    mq_close(mq);
}

// Main function to execute the server and client
int main() {
    create_queue();

    pid_t pid = fork();

    if (pid == 0) {
        // Child process: Fibonacci client
        printf("Starting Fibonacci client...\n");
        fibonacci_client();
        exit(EXIT_SUCCESS);
    } 
    else if (pid > 0) {
        // Parent process: Fibonacci server
        printf("Starting Fibonacci server...\n");
        fibonacci_server();
        wait(NULL);  // Wait for child process to finish
    } 
    else {
        perror("Error during fork");
        exit(EXIT_FAILURE);
    }

    // Cleanup message queue
    mq_unlink(QUEUE_NAME);
    return 0;
}