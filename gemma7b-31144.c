//Gemma-7B DATASET v1.0 Category: Interprocess communication ; Style: visionary
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define IPC_NAME "MyIPC"

typedef struct MsgData {
    long msg_id;
    char data[1024];
} MsgData;

int main() {
    int msg_id, client_fd;
    char buffer[1024];
    struct MsgData msg_data;

    // Create an IPC message queue
    msg_id = msgget(IPC_NAME, IPC_CREAT | IPC_EXCL);
    if (msg_id < 0) {
        perror("Error creating message queue");
        return -1;
    }

    // Connect to the message queue
    client_fd = msgsnd(msg_id, buffer, sizeof(buffer), 0);
    if (client_fd < 0) {
        perror("Error connecting to message queue");
        return -1;
    }

    // Send a message
    strcpy(buffer, "Hello, world!");
    client_fd = msgsnd(msg_id, buffer, sizeof(buffer), 0);
    if (client_fd < 0) {
        perror("Error sending message");
        return -1;
    }

    // Receive a message
    memset(buffer, 0, sizeof(buffer));
    client_fd = msgrcv(msg_id, buffer, sizeof(buffer), 0, 0);
    if (client_fd < 0) {
        perror("Error receiving message");
        return -1;
    }

    // Print the received message
    printf("Received message: %s\n", buffer);

    // Destroy the message queue
    msgctl(msg_id, IPC_RMID, NULL);

    return 0;
}