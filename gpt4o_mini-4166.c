//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>

#define MAX_TEXT 100
#define PROJECT_ID 65

struct message {
    long message_type;
    char text[MAX_TEXT];
};

void send_message(int msgid, const char *text) {
    struct message msg;
    msg.message_type = 1;
    strncpy(msg.text, text, MAX_TEXT);
    
    if (msgsnd(msgid, &msg, sizeof(msg.text), 0) == -1) {
        perror("msgsnd");
        exit(1);
    }
    printf("Sent: %s\n", text);
}

void receive_message(int msgid) {
    struct message msg;
    
    if (msgrcv(msgid, &msg, sizeof(msg.text), 0, 0) == -1) {
        perror("msgrcv");
        exit(1);
    }
    printf("Received: %s\n", msg.text);
}

int main() {
    // Generate unique key based on project ID
    key_t key = ftok("message_queue", PROJECT_ID);
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    // Create message queue
    int msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }

    // Forking a child process
    pid_t pid = fork();
    
    if (pid == -1) {
        perror("fork");
        exit(1);
    }

    // This block runs in the child process
    if (pid == 0) { 
        const char *messages[] = {
            "Hello from child!",
            "Interprocess communication is cool!",
            "Goodbye from child!"
        };
        for (int i = 0; i < 3; i++) {
            send_message(msgid, messages[i]);
            sleep(1); // Sleep for a second to simulate processing
        }
        exit(0); // Child exits
    } else { // This block runs in the parent process
        sleep(1); // Give child time to send messages
        for (int i = 0; i < 3; i++) {
            receive_message(msgid);
        }

        // Cleanup the message queue
        if (msgctl(msgid, IPC_RMID, NULL) == -1) {
            perror("msgctl");
            exit(1);
        }
    }
    return 0;
}