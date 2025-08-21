//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_SIZE 100
#define SERVER_ID 1
#define CLIENT_ID 2

typedef struct {
    long mtype;
    char mtext[MAX_SIZE];
} message;

int main() {
    int server_queue_id, client_queue_id;
    char server_message[MAX_SIZE];
    char client_message[MAX_SIZE];

    // Create a message queue for the server
    server_queue_id = msgget(IPC_PRIVATE, 0666 | IPC_CREAT);
    if (server_queue_id == -1) {
        printf("Error creating server queue\n");
        exit(1);
    }

    // Create a message queue for the client
    client_queue_id = msgget(IPC_PRIVATE, 0666 | IPC_CREAT);
    if (client_queue_id == -1) {
        printf("Error creating client queue\n");
        exit(1);
    }

    // Send a message from the server to the client
    strcpy(server_message, "Hello, client!");
    msgsnd(client_queue_id, &server_message, strlen(server_message), 0);

    // Receive a message from the client
    msgrcv(server_queue_id, &client_message, MAX_SIZE, CLIENT_ID, 0);
    printf("Client message: %s\n", client_message);

    // Send a message from the client to the server
    strcpy(client_message, "Hello, server!");
    msgsnd(server_queue_id, &client_message, strlen(client_message), 0);

    // Receive a message from the server
    msgrcv(client_queue_id, &server_message, MAX_SIZE, SERVER_ID, 0);
    printf("Server message: %s\n", server_message);

    return 0;
}