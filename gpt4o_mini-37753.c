//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <errno.h>

#define MAX_TEXT 100
#define SERVER 1
#define CLIENT 2

typedef struct msg_buffer {
    long msg_type;
    char msg_text[MAX_TEXT];
} msg_buffer;

void server(int msqid) {
    msg_buffer message;
    while (1) {
        // Receive message from client
        if (msgrcv(msqid, &message, sizeof(message.msg_text), CLIENT, 0) == -1) {
            perror("msgrcv failed");
            exit(1);
        }
        printf("Server received: %s\n", message.msg_text);

        // Prepare response
        sprintf(message.msg_text, "Received your message: '%s'", message.msg_text);
        message.msg_type = SERVER;

        // Send response back to client
        if (msgsnd(msqid, &message, sizeof(message.msg_text), 0) == -1) {
            perror("msgsnd failed");
            exit(1);
        }
        printf("Server sent: %s\n", message.msg_text);
    }
}

void client(int msqid) {
    msg_buffer message;
    while (1) {
        // Get input from user
        printf("Client: Enter message (type 'exit' to quit): ");
        fgets(message.msg_text, MAX_TEXT, stdin);
        message.msg_text[strcspn(message.msg_text, "\n")] = 0; // Remove newline

        if (strcmp(message.msg_text, "exit") == 0) {
            break; // Exit if the user types 'exit'
        }

        // Send message to server
        message.msg_type = CLIENT;
        if (msgsnd(msqid, &message, sizeof(message.msg_text), 0) == -1) {
            perror("msgsnd failed");
            exit(1);
        }
        printf("Client sent: %s\n", message.msg_text);

        // Receive response from server
        if (msgrcv(msqid, &message, sizeof(message.msg_text), SERVER, 0) == -1) {
            perror("msgrcv failed");
            exit(1);
        }
        printf("Client received: %s\n", message.msg_text);
    }
}

int main() {
    key_t key = ftok("progfile", 65); // Create a unique key
    int msqid = msgget(key, 0666 | IPC_CREAT); // Create message queue

    if (msqid == -1) {
        perror("msgget failed");
        exit(1);
    }

    if (fork() == 0) {
        // In Child process
        client(msqid);
    } else {
        // In Parent process
        server(msqid);
    }

    // Cleanup
    msgctl(msqid, IPC_RMID, NULL);
    return 0;
}