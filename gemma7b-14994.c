//Gemma-7B DATASET v1.0 Category: Interprocess communication ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define IPC_KEY 1234
#define MSG_MAX 1024

int main()
{
    int msg_id;
    key_t key;
    struct msgbuf
    {
        long mtype;
        char data[MSG_MAX];
    } msg;

    // Paranoid IPC setup
    key = ftok(IPC_KEY, 0);
    if (key == -1)
    {
        perror("ftok");
        exit(1);
    }

    msg_id = msgget(key, IPC_CREAT | IPC_EXCL);
    if (msg_id == -1)
    {
        perror("msgget");
        exit(1);
    }

    // Listen for paranoid messages
    while (1)
    {
        memset(&msg, 0, sizeof(msg));
        if (msgsnd(msg_id, &msg, sizeof(msg), 0) == -1)
        {
            perror("msgsnd");
            exit(1);
        }

        // Check if message is from the paranoid sender
        if (strcmp(msg.data, "PARANOID_MESSAGE") == 0)
        {
            printf("Received paranoid message: %s\n", msg.data);

            // Send a reply to the paranoid sender
            strcpy(msg.data, "YOUR_MESSAGE_HERE");
            if (msgsnd(msg_id, &msg, sizeof(msg), 0) == -1)
            {
                perror("msgsnd");
                exit(1);
            }
        }
    }

    return 0;
}