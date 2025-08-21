//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: post-apocalyptic
// Welcome to the desolate wasteland, survivor.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Our trusty messenger in this barren land.
typedef struct {
    long mtype;       // Our unique message identifier
    char message[100]; // Our gritty message
} Msg;

int main(int argc, char **argv) {

    // Step into the shadows and create a rendezvous point (message queue).
    int msgqid = msgget(IPC_PRIVATE, 0666 | IPC_CREAT);
    if (msgqid == -1) {
        perror("Failed to establish communication hub");
        return EXIT_FAILURE;
    }

    // Initialize our communication protocol.
    Msg msg;
    msg.mtype = 1;

    // Let's begin our perilous journey.
    while (1) {
        // Listen for transmissions from our fellow survivors.
        if (msgrcv(msgqid, &msg, sizeof(Msg) - sizeof(long), 1, 0) == -1) {
            perror("Failed to receive transmission");
            return EXIT_FAILURE;
        }

        // Decipher the message from the depths of the wasteland.
        printf("\nTransmission received:\n%s", msg.message);

        // Send a response, echoing the darkness that surrounds us.
        strcpy(msg.message, "Echo from the desolate wasteland");
        if (msgsnd(msgqid, &msg, sizeof(Msg) - sizeof(long), 0) == -1) {
            perror("Failed to send response");
            return EXIT_FAILURE;
        }
    }

    // We have fulfilled our purpose in this forsaken land.
    msgctl(msgqid, IPC_RMID, NULL);
    return EXIT_SUCCESS;
}