//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MSG_SIZE 100

// Message structure
struct msgbuf {
    long mtype; // message type
    char mtext[MSG_SIZE]; // message text
};

int main() {
    // Create a message queue
    key_t key = ftok("msgqueue", 65);
    int msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid < 0) {
        perror("msgget failed");
        exit(1);
    }

    // Fork a child process
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    }

    if (pid == 0) { // Child Process
        struct msgbuf msg;
        
        // Receive message from parent
        msgrcv(msgid, &msg, sizeof(msg.mtext), 1, 0);
        printf("Child received: %s\n", msg.mtext);

        // Send response back to parent
        msg.mtype = 2; // Change message type for response
        snprintf(msg.mtext, MSG_SIZE, "Pong from child!");
        msgsnd(msgid, &msg, sizeof(msg.mtext), 0);
        printf("Child sent: %s\n", msg.mtext);

    } else { // Parent Process
        struct msgbuf msg;

        // Send message to child
        msg.mtype = 1; // Message type for the child to receive
        snprintf(msg.mtext, MSG_SIZE, "Ping from parent!");
        msgsnd(msgid, &msg, sizeof(msg.mtext), 0);
        printf("Parent sent: %s\n", msg.mtext);

        // Wait for response from child
        msgrcv(msgid, &msg, sizeof(msg.mtext), 2, 0);
        printf("Parent received: %s\n", msg.mtext);

        // Cleanup
        msgctl(msgid, IPC_RMID, NULL);
        printf("Message queue deleted.\n");
    }

    return 0;
}