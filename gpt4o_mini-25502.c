//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>

#define MESSAGE_SIZE 256

// Structure for the message queue
struct message {
    long msg_type;
    char msg_text[MESSAGE_SIZE];
};

// The error handling macro
#define CHECK_ERR(expr, msg)          \
    do {                               \
        if ((expr) == -1) {           \
            perror(msg);              \
            exit(EXIT_FAILURE);        \
        }                              \
    } while (0)

void sender(int msq_id) {
    struct message msg;
    msg.msg_type = 1; // Setting the type of message as 1

    for (int i = 0; i < 5; i++) {
        snprintf(msg.msg_text, MESSAGE_SIZE, "Message %d from sender!", i + 1);
        CHECK_ERR(msgsnd(msq_id, &msg, sizeof(msg.msg_text), 0), "msgsnd failed");
        printf("Sender: Sent: %s\n", msg.msg_text);
        sleep(1); // Sleep for a moment
    }

    // Sending termination message
    msg.msg_type = 2; // Type for termination
    snprintf(msg.msg_text, MESSAGE_SIZE, "END");
    CHECK_ERR(msgsnd(msq_id, &msg, sizeof(msg.msg_text), 0), "msgsnd failed");
    printf("Sender: Sent termination message!\n");
}

void receiver(int msq_id) {
    struct message msg;

    while (1) {
        CHECK_ERR(msgrcv(msq_id, &msg, sizeof(msg.msg_text), 0, 0), "msgrcv failed");
        if (msg.msg_type == 2) {
            printf("Receiver: Termination message received!\n");
            break;
        }
        printf("Receiver: Received: %s\n", msg.msg_text);
    }
}

int main() {
    // Create a unique key for the message queue
    key_t key = ftok("progfile", 65);
    CHECK_ERR(key, "ftok failed");

    // Create the message queue
    int msq_id = msgget(key, 0666 | IPC_CREAT);
    CHECK_ERR(msq_id, "msgget failed");

    // Create child processes for sender and receiver
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        // Child process for sender
        sender(msq_id);
        exit(0);
    } else {
        // Parent process for receiver
        receiver(msq_id);
        wait(NULL); // Wait for the sender process to finish
        CHECK_ERR(msgctl(msq_id, IPC_RMID, NULL), "msgctl failed"); // Clean-up message queue
    }

    return 0;
}