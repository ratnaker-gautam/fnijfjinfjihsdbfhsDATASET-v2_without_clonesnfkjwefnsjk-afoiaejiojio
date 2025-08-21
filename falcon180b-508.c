//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define TRUE 1
#define FALSE 0
#define MAX_MSG_SIZE 100

// Message queue key
#define KEY 1234

// Message structure
typedef struct {
    long mtype;
    char mtext[MAX_MSG_SIZE];
} message_t;

int main(int argc, char *argv[]) {

    // Message queue IDs
    int msqid_server, msqid_client;

    // Create message queue for server
    msqid_server = msgget(KEY, IPC_CREAT | 0666);
    if (msqid_server == -1) {
        printf("Error creating message queue for server\n");
        exit(1);
    }

    // Create message queue for client
    msqid_client = msgget(KEY, IPC_CREAT | 0666);
    if (msqid_client == -1) {
        printf("Error creating message queue for client\n");
        exit(1);
    }

    // Server process
    if (fork() == 0) {
        printf("Server process started\n");

        // Receive message from client
        message_t msg;
        msgsnd(msqid_client, &msg, sizeof(message_t), 0);

        // Send response to client
        msg.mtype = 2;
        strcpy(msg.mtext, "Hello from server");
        msgsnd(msqid_server, &msg, sizeof(message_t), 0);

        exit(0);
    }

    // Client process
    else {
        printf("Client process started\n");

        // Send message to server
        message_t msg;
        msg.mtype = 1;
        strcpy(msg.mtext, "Hello from client");
        msgsnd(msqid_server, &msg, sizeof(message_t), 0);

        // Receive response from server
        msg.mtype = 0;
        msgrcv(msqid_client, &msg, sizeof(message_t), 2, 0);

        printf("Message from server: %s\n", msg.mtext);

        exit(0);
    }
}