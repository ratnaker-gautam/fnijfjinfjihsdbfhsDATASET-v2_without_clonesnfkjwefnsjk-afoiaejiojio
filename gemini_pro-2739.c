//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

struct MyMessage {
    long mtype;
    char mtext[256];
};

int main() {
    // Create message queue
    int queueId = msgget(1234, IPC_CREAT | 0666);
    if (queueId < 0) {
        perror("msgget");
        return 1;
    }

    // Create and send message 1
    struct MyMessage message1 = {
        .mtype = 1,
        .mtext = "Hello from first process!",
    };
    if (msgsnd(queueId, &message1, sizeof(message1), 0) < 0) {
        perror("msgsnd");
        return 1;
    }

    // Create and send message 2
    struct MyMessage message2 = {
        .mtype = 2,
        .mtext = "Hello from second process!",
    };
    if (msgsnd(queueId, &message2, sizeof(message2), 0) < 0) {
        perror("msgsnd");
        return 1;
    }

    // Receive message 1 (from second process)
    struct MyMessage receivedMessage1;
    if (msgrcv(queueId, &receivedMessage1, sizeof(receivedMessage1), 1, 0) < 0) {
        perror("msgrcv");
        return 1;
    }
    printf("Received from second process: %s\n", receivedMessage1.mtext);

    // Receive message 2 (from first process)
    struct MyMessage receivedMessage2;
    if (msgrcv(queueId, &receivedMessage2, sizeof(receivedMessage2), 2, 0) < 0) {
        perror("msgrcv");
        return 1;
    }
    printf("Received from first process: %s\n", receivedMessage2.mtext);

    // Remove message queue
    if (msgctl(queueId, IPC_RMID, NULL) < 0) {
        perror("msgctl");
        return 1;
    }

    return 0;
}