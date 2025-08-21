//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>

#define MAX_TEXT 512

struct msg_buffer {
    long msg_type;
    char text[MAX_TEXT];
};

void signal_handler(int sig) {
    printf("Caught signal %d, exiting...\n", sig);
    exit(0);
}

void paranoid_message_passer(int msgid) {
    struct msg_buffer message;
    int running = 1;

    while (running) {
        printf("Paranoid sender: Enter a message to send (or type 'exit' to quit): ");
        fgets(message.text, MAX_TEXT, stdin);
        message.msg_type = 1;

        if (strncmp(message.text, "exit", 4) == 0) {
            running = 0;
            continue;
        }

        // Ensure the message is sent with paranoia.
        if (msgsnd(msgid, &message, sizeof(message.text), 0) == -1) {
            perror("Error sending message");
            continue;
        }

        printf("Paranoid sender: Message sent successfully!\n");
        sleep(1);
    }

    printf("Sender exiting...\n");
}

void paranoid_message_receiver(int msgid) {
    struct msg_buffer message;
    int running = 1;

    while (running) {
        // Receive the message
        if (msgrcv(msgid, &message, sizeof(message.text), 1, 0) == -1) {
            perror("Error receiving message");
            continue;
        }

        printf("Paranoid receiver: Received message: %s", message.text);
        if (strncmp(message.text, "exit", 4) == 0) {
            running = 0;
        }
        sleep(1);
    }

    printf("Receiver exiting...\n");
}

int main() {
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);

    key_t key = ftok("msgqueuefile", 65);
    if (key == -1) {
        perror("ftok failed");
        exit(1);
    }

    int msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget failed");
        exit(1);
    }

    pid_t pid = fork();

    if (pid == -1) {
        perror("Fork failed");
        exit(1);
    }

    if (pid == 0) {
        // Child process to receive messages
        paranoid_message_receiver(msgid);
    } else {
        // Parent process to send messages
        paranoid_message_passer(msgid);
        wait(NULL);

        // Clean up message queue after receiver has finished
        if (msgctl(msgid, IPC_RMID, NULL) == -1) {
            perror("Error removing message queue");
            exit(1);
        }
        printf("Message queue removed successfully.\n");
    }

    return 0;
}