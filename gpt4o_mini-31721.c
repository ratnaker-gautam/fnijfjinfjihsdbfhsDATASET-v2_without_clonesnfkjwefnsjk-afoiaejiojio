//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>
#include <sys/wait.h>

#define MSG_SIZE 100
#define MSG_TYPE 1

// Define the message structure
struct message {
    long msg_type;
    char msg_text[MSG_SIZE];
};

// Function prototypes
void sender(int msg_id);
void receiver(int msg_id);

int main() {
    int msg_id;
    key_t key = ftok("progfile", 65); // Generate unique key

    // Create message queue
    msg_id = msgget(key, 0666 | IPC_CREAT);
    if (msg_id == -1) {
        perror("msgget");
        exit(1);
    }

    // Create child process for sending and receiving
    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork Failed");
        exit(1);
    }

    if (pid == 0) {
        // In child process - receiver
        receiver(msg_id);
    } else {
        // Parent process - sender
        sender(msg_id);
        wait(NULL); // Wait for child to finish
    }

    // Clean up message queue
    if (msgctl(msg_id, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(1);
    }

    return 0;
}

void sender(int msg_id) {
    struct message msg;
    for (int i = 0; i < 5; i++) {
        msg.msg_type = MSG_TYPE;
        sprintf(msg.msg_text, "Message %d from sender", i + 1);
        
        // Send message
        if (msgsnd(msg_id, &msg, sizeof(msg.msg_text), 0) == -1) {
            perror("msgsnd");
            exit(1);
        }
        printf("Sent: %s\n", msg.msg_text);
        sleep(1); // Delay to simulate work
    }
}

void receiver(int msg_id) {
    struct message msg;
    for (int i = 0; i < 5; i++) {
        // Receive message
        if (msgrcv(msg_id, &msg, sizeof(msg.msg_text), MSG_TYPE, 0) == -1) {
            perror("msgrcv");
            exit(1);
        }
        printf("Received: %s\n", msg.msg_text);
    }
}