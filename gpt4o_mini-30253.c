//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>

#define MAX_TEXT 100
#define MSG_SIZE sizeof(struct message) - sizeof(long)

struct message {
    long msg_type;
    char text[MAX_TEXT];
};

// The Detective class who will act like Sherlock Holmes
void detective(int msgid) {
    struct message msg;
    msg.msg_type = 1;
    snprintf(msg.text, MAX_TEXT, "Elementary, my dear Watson! The clue lies in the details.");

    // Sending message to the Watson (assistant)
    msgsnd(msgid, &msg, MSG_SIZE, 0);
    printf("Detective: Sent message to Watson.\n");
}

// The Assistant class who plays Watson's role
void assistant(int msgid) {
    struct message msg;

    // Wait for the message from the detective
    msgrcv(msgid, &msg, MSG_SIZE, 0, 0);
    printf("Assistant (Watson): Received message - %s\n", msg.text);

    // Analysis and response
    snprintf(msg.text, MAX_TEXT, "Indeed, but what if the next clue is hidden in plain sight?");
    msg.msg_type = 2;

    // Sending back a response message
    msgsnd(msgid, &msg, MSG_SIZE, 0);
    printf("Assistant: Sent message back to the Detective.\n");
}

// The final showdown of facts
void showdown(int msgid) {
    struct message msg;

    // Wait for the assistant's response
    msgrcv(msgid, &msg, MSG_SIZE, 0, 0);
    printf("Detective: Received message from Watson - %s\n", msg.text);

    // Final deduction
    printf("Detective: The case is now clear. The next clue must be right where we started - at Baker Street!\n");
}

int main() {
    int msgid;

    // Creating a message queue
    msgid = msgget(IPC_PRIVATE, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget");
        exit(EXIT_FAILURE);
    }

    // Forking to create the Detective and Assistant processes
    pid_t detective_pid = fork();
    if (detective_pid == 0) {
        // Child process for Detective
        sleep(1); // Ensures Detective runs after queue is ready
        detective(msgid);
        exit(EXIT_SUCCESS);
    }

    pid_t assistant_pid = fork();
    if (assistant_pid == 0) {
        // Child process for Assistant
        assistant(msgid);
        exit(EXIT_SUCCESS);
    }

    // Parent process waits for both children
    wait(NULL);
    wait(NULL);

    // Final investigation
    showdown(msgid);

    // Cleanup - removing the message queue
    msgctl(msgid, IPC_RMID, NULL);
    return 0;
}