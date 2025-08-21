//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>
#include <sys/wait.h>

#define BUFFER_SIZE 256
#define QUEUE_KEY 1234
#define TRUE 1

// Define a structure to send messages
struct message {
    long mtype;
    char text[BUFFER_SIZE];
};

void scribe() {
    int msgid;
    struct message msg;
    
    // Create message queue
    msgid = msgget(QUEUE_KEY, IPC_CREAT | 0666);
    if (msgid < 0) {
        perror("Could not create message queue");
        exit(EXIT_FAILURE);
    }

    while (TRUE) {
        printf("Enter your decree (Enter 'exit' to finish): ");
        fgets(msg.text, BUFFER_SIZE, stdin);

        // Trim newline character from input
        msg.text[strcspn(msg.text, "\n")] = 0;

        // If the scribe wishes to end the writing
        if (strcmp(msg.text, "exit") == 0) {
            msgctl(msgid, IPC_RMID, NULL); // Remove message queue
            exit(EXIT_SUCCESS);
        }

        msg.mtype = 1; // Message type needs to be set
        msgsnd(msgid, &msg, sizeof(msg.text), 0); // Send the decree
        printf("Scribe has sent a decree!\n");
    }
}

void messenger() {
    int msgid;
    struct message msg;

    // Getting the message queue
    msgid = msgget(QUEUE_KEY, 0666);
    if (msgid < 0) {
        perror("Could not access message queue");
        exit(EXIT_FAILURE);
    }

    while (TRUE) {
        // Receive message
        msgrcv(msgid, &msg, sizeof(msg.text), 0, 0);
        printf("Messenger has received a decree: %s\n", msg.text);
    }
}

int main() {
    pid_t pid;

    // Create the scribe and messenger processes
    pid = fork();
    if (pid < 0) {
        perror("Failure in creating process");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // Child process becomes the scribe
        scribe();
    } else {
        // Parent process becomes the messenger
        messenger();
        wait(NULL); // Wait for the scribe to finish
    }

    return 0;
}