//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <mqueue.h>
#include <signal.h>

#define QUEUE_NAME "/my_message_queue"
#define MAX_SIZE 256
#define MSG_STOP "exit"

// Function to handle cleanup on termination
void cleanup() {
    mq_unlink(QUEUE_NAME);
}

int main() {
    signal(SIGINT, cleanup); // Clean up on SIGINT

    // Create the message queue
    mqd_t mq;
    struct mq_attr attr;
    attr.mq_flags = 0;
    attr.mq_maxmsg = 10;
    attr.mq_msgsize = MAX_SIZE;
    attr.mq_curmsgs = 0;

    mq = mq_open(QUEUE_NAME, O_CREAT | O_RDWR, 0644, &attr);
    if (mq == (mqd_t)-1) {
        perror("mq_open");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        cleanup();
        exit(EXIT_FAILURE);
    }

    // Producer process
    if (pid > 0) {
        char buffer[MAX_SIZE];

        while (1) {
            printf("Producer: Enter a message (type 'exit' to quit): ");
            fgets(buffer, MAX_SIZE, stdin);
            buffer[strcspn(buffer, "\n")] = '\0'; // Remove newline

            if (mq_send(mq, buffer, strlen(buffer) + 1, 0) == -1) {
                perror("mq_send");
                cleanup();
                exit(EXIT_FAILURE);
            }

            if (strcmp(buffer, MSG_STOP) == 0) {
                break; // Stop the producer if "exit" is typed
            }
        }

        wait(NULL); // Wait for the consumer to finish
    } 
    // Consumer process
    else {
        char buffer[MAX_SIZE];
        while (1) {
            ssize_t bytes_read = mq_receive(mq, buffer, MAX_SIZE, NULL);
            if (bytes_read >= 0) {
                printf("Consumer: Received message: %s\n", buffer);
                if (strcmp(buffer, MSG_STOP) == 0) {
                    break; // Stop the consumer if "exit" is received
                }
            } else {
                perror("mq_receive");
                cleanup();
                exit(EXIT_FAILURE);
            }
        }
    }

    // Cleanup
    cleanup();
    return 0;
}