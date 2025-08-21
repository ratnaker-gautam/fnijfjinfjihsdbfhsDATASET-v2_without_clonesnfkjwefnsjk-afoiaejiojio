//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MSGKEY 1234

struct my_msg_st {
    long int my_msg_type;
    char my_text[200];
};

int main() {
    int running = 1;
    int msgid;
    struct my_msg_st some_data;
    char buffer[200];

    // Create a message queue
    msgid = msgget(MSGKEY, IPC_CREAT | 0666);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }

    // Send a message
    some_data.my_msg_type = 1;
    strcpy(some_data.my_text, "Hello, world!");
    if (msgsnd(msgid, &some_data, sizeof(some_data.my_text), 0) == -1) {
        perror("msgsnd");
        exit(1);
    }

    // Receive a message
    if (msgrcv(msgid, &some_data, sizeof(some_data.my_text), 1, 0) == -1) {
        perror("msgrcv");
        exit(1);
    }

    // Display the message
    printf("Received: %s\n", some_data.my_text);

    // Delete the message queue
    if (msgctl(msgid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(1);
    }

    return 0;
}