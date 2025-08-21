//Gemma-7B DATASET v1.0 Category: Interprocess communication ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define IPC_KEY 1234

int main()
{
    int msg_id;
    char buffer[1024];
    struct msg_st
    {
        long msg_id;
        char data[1024];
    } message;

    // Create a message queue
    msg_id = msgget(IPC_KEY, IPC_CREAT | IPC_EXCL);
    if (msg_id == -1)
    {
        perror("Error creating message queue");
        exit(1);
    }

    // Send a message
    printf("Enter your message: ");
    fgets(buffer, 1024, stdin);

    message.msg_id = msg_id;
    strcpy(message.data, buffer);

    if (msgsnd(msg_id, &message, sizeof(message), 0) == -1)
    {
        perror("Error sending message");
        exit(1);
    }

    // Receive a message
    memset(buffer, 0, 1024);

    if (msgrcv(msg_id, &message, sizeof(message), 0, 0) == -1)
    {
        perror("Error receiving message");
        exit(1);
    }

    // Print the received message
    printf("Received message: %s\n", message.data);

    // Destroy the message queue
    msgctl(msg_id, IPC_RMID, NULL);

    return 0;
}