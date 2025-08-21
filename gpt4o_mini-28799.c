//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>

#define MAX_TEXT 512
#define SERVER_MSG_TYPE 1
#define CLIENT_MSG_TYPE 2
#define QUEUE_KEY 1234

struct msg_buffer {
    long msg_type;
    char msg_text[MAX_TEXT];
};

void child_process() {
    struct msg_buffer message;
    int msgid;

    // Get message queue identifier
    msgid = msgget(QUEUE_KEY, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget failed");
        exit(EXIT_FAILURE);
    }

    // Send messages to the server
    for (int i = 0; i < 5; i++) {
        message.msg_type = CLIENT_MSG_TYPE;
        snprintf(message.msg_text, sizeof(message.msg_text), "Hello from child! Message number: %d", i + 1);
        if (msgsnd(msgid, &message, sizeof(message.msg_text), 0) == -1) {
            perror("msgsnd failed");
            exit(EXIT_FAILURE);
        }
        sleep(1); // Simulate some processing time
    }

    // Send termination message
    message.msg_type = CLIENT_MSG_TYPE;
    strcpy(message.msg_text, "exit");
    if (msgsnd(msgid, &message, sizeof(message.msg_text), 0) == -1) {
        perror("msgsnd failed");
        exit(EXIT_FAILURE);
    }

    exit(EXIT_SUCCESS);
}

void parent_process() {
    struct msg_buffer message;
    int msgid;

    // Get message queue identifier
    msgid = msgget(QUEUE_KEY, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Receive messages from child
        if (msgrcv(msgid, &message, sizeof(message.msg_text), SERVER_MSG_TYPE, 0) == -1) {
            perror("msgrcv failed");
            exit(EXIT_FAILURE);
        }

        // Check for exit message
        if (strcmp(message.msg_text, "exit") == 0) {
            printf("Child has finished sending messages.\n");
            break;
        }

        printf("Received from child: %s\n", message.msg_text);
    }

    // Clean up message queue
    if (msgctl(msgid, IPC_RMID, NULL) == -1) {
        perror("msgctl failed");
        exit(EXIT_FAILURE);
    }
}

int main() {
    pid_t pid;

    // Create a child process
    pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // In child process
        child_process();
    } else {
        // In parent process
        parent_process();
        wait(NULL); // Wait for child process to finish
    }

    return 0;
}