//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>
#include <pthread.h>

#define MAX_TEXT 100
#define MSG_KEY 1234

// Message structure for communication
struct message {
    long msg_type;
    char text[MAX_TEXT];
};

// Function to send messages
void* sender(void* arg) {
    int msg_id = msgget(MSG_KEY, 0666 | IPC_CREAT);
    if (msg_id == -1) {
        perror("msgget");
        exit(EXIT_FAILURE);
    }

    struct message msg;
    msg.msg_type = 1;

    for (int i = 0; i < 5; i++) {
        sprintf(msg.text, "Message %d from sender", i + 1);
        if (msgsnd(msg_id, &msg, sizeof(msg.text), 0) == -1) {
            perror("msgsnd");
            exit(EXIT_FAILURE);
        }
        printf("Sender: %s\n", msg.text);
        sleep(1);
    }

    // Sending an exit message
    msg.msg_type = 2;
    sprintf(msg.text, "exit");
    msgsnd(msg_id, &msg, sizeof(msg.text), 0);

    pthread_exit(NULL);
}

// Function to receive messages
void* receiver(void* arg) {
    int msg_id = msgget(MSG_KEY, 0666 | IPC_CREAT);
    if (msg_id == -1) {
        perror("msgget");
        exit(EXIT_FAILURE);
    }

    struct message msg;

    while (1) {
        if (msgrcv(msg_id, &msg, sizeof(msg.text), 0, 0) == -1) {
            perror("msgrcv");
            exit(EXIT_FAILURE);
        }

        if (msg.msg_type == 2 && strcmp(msg.text, "exit") == 0) {
            printf("Receiver: Exiting...\n");
            break;
        }

        printf("Receiver: %s\n", msg.text);
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t sender_thread, receiver_thread;

    // Create sender thread
    if (pthread_create(&sender_thread, NULL, sender, NULL) != 0) {
        perror("Failed to create sender thread");
        return EXIT_FAILURE;
    }

    // Create receiver thread
    if (pthread_create(&receiver_thread, NULL, receiver, NULL) != 0) {
        perror("Failed to create receiver thread");
        return EXIT_FAILURE;
    }

    // Wait for threads to finish
    pthread_join(sender_thread, NULL);
    pthread_join(receiver_thread, NULL);

    // Cleanup the message queue
    int msg_id = msgget(MSG_KEY, 0666 | IPC_CREAT);
    if (msg_id != -1) {
        msgctl(msg_id, IPC_RMID, NULL);
    }

    return EXIT_SUCCESS;
}