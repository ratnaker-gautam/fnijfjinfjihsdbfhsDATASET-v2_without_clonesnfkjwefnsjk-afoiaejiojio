//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>

#define MAX_TEXT 512
#define PROJECT_ID 'A'
#define MSG_TYPE 1

struct message {
    long msg_type;
    char text[MAX_TEXT];
};

// Function to create a message queue
int create_msg_queue() {
    key_t key = ftok("progfile", PROJECT_ID);
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    int msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }

    return msgid;
}

// Function to send a message
void send_message(int msgid, const char *text) {
    struct message msg;
    msg.msg_type = MSG_TYPE;
    strncpy(msg.text, text, MAX_TEXT);

    if (msgsnd(msgid, &msg, sizeof(msg.text), 0) == -1) {
        perror("msgsnd");
        exit(1);
    }
}

// Function to receive a message
void receive_message(int msgid) {
    struct message msg;

    if (msgrcv(msgid, &msg, sizeof(msg.text), MSG_TYPE, 0) == -1) {
        perror("msgrcv");
        exit(1);
    }

    printf("Received: %s\n", msg.text);
}

// Function to clean up the message queue
void clean_up(int msgid) {
    if (msgctl(msgid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(1);
    }
}

int main() {
    int msgid = create_msg_queue();
    
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        exit(1);
    }

    if (pid == 0) { // Child process
        sleep(1); // Ensuring parent sends message first
        receive_message(msgid);
    } else { // Parent process
        const char *messages[] = {
            "Hello from the parent process!",
            "Inter-process communication using message queues.",
            "Sending more messages...",
            "Goodbye from the parent process!"
        };

        for (int i = 0; i < sizeof(messages) / sizeof(messages[0]); i++) {
            send_message(msgid, messages[i]);
            sleep(1);
        }

        wait(NULL); // Wait for child process to finish

        clean_up(msgid);
        printf("Message queue cleaned up.\n");
    }

    return 0;
}