//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

#define MAX_TEXT 512

// Define the message structure
struct message {
    long msg_type;
    char text[MAX_TEXT];
};

// Function to send a message
void send_message(int msgid, const char *text, long msg_type) {
    struct message msg;
    msg.msg_type = msg_type;
    strncpy(msg.text, text, MAX_TEXT);
    if (msgsnd(msgid, &msg, sizeof(msg.text), 0) == -1) {
        perror("msgsnd failed");
        exit(EXIT_FAILURE);
    }
    printf("Sent: %s\n", msg.text);
}

// Function to receive a message
void receive_message(int msgid, long msg_type) {
    struct message msg;
    if (msgrcv(msgid, &msg, sizeof(msg.text), msg_type, 0) == -1) {
        perror("msgrcv failed");
        exit(EXIT_FAILURE);
    }
    printf("Received: %s\n", msg.text);
}

int main() {
    pid_t pid;
    int msgid;
    key_t key = ftok("msgfile", 65); // Generate unique key
    if ((msgid = msgget(key, 0666 | IPC_CREAT)) == -1) {
        perror("msgget failed");
        exit(EXIT_FAILURE);
    }

    pid = fork(); // Create child process

    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) { // Parent process
        // Send messages
        send_message(msgid, "Hello from Parent!", 1);
        sleep(1); // Wait for the child to receive
        send_message(msgid, "Goodbye from Parent!", 1);
        wait(NULL); // Wait for child to finish
    } else { // Child process
        sleep(1); // Allow the parent to send the first message
        receive_message(msgid, 1);
        receive_message(msgid, 1); 
    }

    // Cleanup
    if (msgctl(msgid, IPC_RMID, NULL) == -1) {
        perror("msgctl failed");
        exit(EXIT_FAILURE);
    }

    printf("Message Queue deleted.\n");
    return 0;
}