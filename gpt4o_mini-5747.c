//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <errno.h>

#define MSG_SIZE 256
#define QUEUE_KEY 1234

struct msg_buffer {
    long msg_type; // Must be > 0
    char msg_text[MSG_SIZE];
};

void paranoid_log(const char *message) {
    FILE *log_file = fopen("paranoid_log.txt", "a");
    if (log_file == NULL) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }
    fprintf(log_file, "%s\n", message);
    fclose(log_file);
}

void checkpoint(const char *checkpoint_message) {
    paranoid_log(checkpoint_message);
    printf("Checkpoint: %s\n", checkpoint_message);
}

void error_exit(const char *message) {
    perror(message);
    paranoid_log(message);
    exit(EXIT_FAILURE);
}

int main() {
    int msgid;
    struct msg_buffer message;
    pid_t pid;

    paranoid_log("Starting paranoid IPC program");

    // Create message queue
    msgid = msgget(QUEUE_KEY, 0666 | IPC_CREAT);
    if (msgid < 0) {
        error_exit("Message queue creation failed");
    }

    checkpoint("Message queue created");

    // Fork a new process
    pid = fork();
    if (pid < 0) {
        error_exit("Fork failed");
    }

    if (pid == 0) { 
        // Child Process
        paranoid_log("Child process started");

        // Simulate message passing by sending a message
        message.msg_type = 1;
        strncpy(message.msg_text, "Hello from Child!", MSG_SIZE);
        
        if (msgsnd(msgid, &message, sizeof(message.msg_text), 0) < 0) {
            error_exit("Message sending failed");
        }

        checkpoint("Child sent message");
        exit(EXIT_SUCCESS);
    } else { 
        // Parent Process
        paranoid_log("Parent process waiting for messages");

        // Wait for child to finish
        wait(NULL);
        checkpoint("Child process has completed");

        // Receive message
        if (msgrcv(msgid, &message, sizeof(message.msg_text), 0, 0) < 0) {
            error_exit("Message receiving failed");
        }

        checkpoint("Parent received message");
        printf("Received: %s\n", message.msg_text);

        // Cleanup: Remove the message queue
        if (msgctl(msgid, IPC_RMID, NULL) < 0) {
            error_exit("Failed to remove message queue");
        }

        checkpoint("Message queue removed");
    }

    paranoid_log("Program completed successfully");
    return 0;
}