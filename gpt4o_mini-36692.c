//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>

#define MAX_TEXT 100
#define MSG_SIZE sizeof(struct msg_buffer) - sizeof(long)

struct msg_buffer {
    long msg_type;
    char text[MAX_TEXT];
};

void producer(int msg_id) {
    struct msg_buffer message;
    while(1) {
        printf("Producer: Enter text to send (type 'exit' to quit): ");
        fgets(message.text, MAX_TEXT, stdin);
        message.text[strcspn(message.text, "\n")] = 0; // Remove trailing newline

        if (strcmp(message.text, "exit") == 0) {
            message.msg_type = 1;
            snprintf(message.text, sizeof(message.text), "Producer finished.");
            msgsnd(msg_id, &message, MSG_SIZE, 0);
            break;
        }

        message.msg_type = 1;
        msgsnd(msg_id, &message, MSG_SIZE, 0);
        printf("Producer: Sent message - \"%s\"\n", message.text);
    }
}

void consumer(int msg_id) {
    struct msg_buffer message;
    while(1) {
        msgrcv(msg_id, &message, MSG_SIZE, 1, 0);
        if (strcmp(message.text, "Producer finished.") == 0) {
            printf("Consumer: Producer ended sending messages.\n");
            break;
        }
        printf("Consumer: Received message - \"%s\"\n", message.text);
    }
}

int main() {
    int msg_id;
    key_t key = ftok("progfile", 65);

    // Create message queue & check for errors
    msg_id = msgget(key, 0666 | IPC_CREAT);
    if (msg_id == -1) {
        perror("msgget failed");
        return EXIT_FAILURE;
    }

    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        // Child process: Consumer
        consumer(msg_id);
    } else {
        // Parent process: Producer
        producer(msg_id);
        wait(NULL); // Wait for child process to finish
        msgctl(msg_id, IPC_RMID, NULL); // Destroy the message queue
        printf("Message queue removed.\n");
    }

    return EXIT_SUCCESS;
}