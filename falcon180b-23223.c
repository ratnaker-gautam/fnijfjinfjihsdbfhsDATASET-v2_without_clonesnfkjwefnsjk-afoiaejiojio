//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define BUFFER_SIZE 100

// Message structure
struct message {
    long mtype;
    char mtext[BUFFER_SIZE];
};

// Function to print message
void print_message(struct message *msg) {
    printf("Message: %s\n", msg->mtext);
}

int main() {
    // Create message queue
    key_t key = ftok(".", 'a');
    int msgid = msgget(key, IPC_CREAT | 0666);

    if (msgid == -1) {
        printf("Error creating message queue\n");
        exit(1);
    }

    // Send and receive messages
    for (int i = 0; i < 5; i++) {
        struct message msg;
        msg.mtype = i + 1;
        strcpy(msg.mtext, "Hello World!");

        if (msgsnd(msgid, &msg, BUFFER_SIZE, 0) == -1) {
            printf("Error sending message\n");
            exit(1);
        }

        struct message received_msg;
        if (msgrcv(msgid, &received_msg, BUFFER_SIZE, i + 1, 0) == -1) {
            printf("Error receiving message\n");
            exit(1);
        }

        print_message(&received_msg);
    }

    return 0;
}

// End of program