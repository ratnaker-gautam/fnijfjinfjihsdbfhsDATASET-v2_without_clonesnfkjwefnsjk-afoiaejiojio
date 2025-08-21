//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>

#define MSG_SIZE 128
#define PERMISSION 0666

// Structure for message queue
struct msg_buffer {
    long msg_type;
    char msg_text[MSG_SIZE];
};

// Function to produce data
void producer(int msg_id) {
    struct msg_buffer message;
    message.msg_type = 1; // message type can be used to differentiate between types of messages

    for (int i = 0; i < 5; i++) {
        snprintf(message.msg_text, MSG_SIZE, "Data %d from Producer", i + 1);
        msgsnd(msg_id, &message, sizeof(message.msg_text), 0);
        printf("Producer sent: %s\n", message.msg_text);
        sleep(1); // sleep for a second
    }

    // Sending termination signal
    message.msg_text[0] = '\0'; // empty message
    msgsnd(msg_id, &message, sizeof(message.msg_text), 0);
}

// Function to consume data
void consumer(int msg_id) {
    struct msg_buffer message;

    while (1) {
        msgrcv(msg_id, &message, sizeof(message.msg_text), 0, 0);
        if (message.msg_text[0] == '\0') {
            printf("Consumer received termination signal.\n");
            break;
        }
        printf("Consumer received: %s\n", message.msg_text);
        sleep(2); // sleep for two seconds
    }
}

int main() {
    int msg_id;

    // Create message queue
    msg_id = msgget(IPC_PRIVATE, PERMISSION);
    if (msg_id == -1) {
        perror("msgget failed");
        exit(EXIT_FAILURE);
    }

    // Forking the process for producer and consumer
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    // Inside producer process
    if (pid == 0) {
        producer(msg_id);
        exit(EXIT_SUCCESS);
    }

    // Inside consumer process
    else {
        consumer(msg_id);
        wait(NULL); // Waiting for producer to finish
        // Cleanup the message queue
        msgctl(msg_id, IPC_RMID, NULL);
    }

    return 0;
}