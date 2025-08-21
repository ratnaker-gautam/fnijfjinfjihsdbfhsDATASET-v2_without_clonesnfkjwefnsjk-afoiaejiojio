//Gemma-7B DATASET v1.0 Category: Interprocess communication ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MSG_Q_NAME "my_msg_queue"
#define MSG_TYPE 1
#define MSG_SIZE 1024

int main()
{
    int msg_id;
    struct msg_st {
        long m_type;
        char m_mtext[MSG_SIZE];
    } msg;

    // Create a message queue
    msg_id = msgget(IPC_PRIVATE, IPC_CREAT | IPC_EXCL);
    if (msg_id < 0)
    {
        perror("Error creating message queue");
        exit(1);
    }

    // Send a message
    msg.m_type = MSG_TYPE;
    strcpy(msg.m_mtext, "Hello, world!");
    if (msgsnd(msg_id, &msg, sizeof(msg), 0) < 0)
    {
        perror("Error sending message");
        exit(1);
    }

    // Receive a message
    memset(&msg, 0, sizeof(msg));
    if (msgrcv(msg_id, &msg, sizeof(msg), 0, 0) < 0)
    {
        perror("Error receiving message");
        exit(1);
    }

    // Print the received message
    printf("Received message: %s\n", msg.m_mtext);

    // Destroy the message queue
    msgctl(msg_id, IPC_RMID, NULL);

    return 0;
}