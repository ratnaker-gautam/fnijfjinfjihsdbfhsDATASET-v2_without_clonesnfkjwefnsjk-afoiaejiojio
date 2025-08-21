//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>

#define MAX_TEXT 100

// Define the message structure
struct message {
    long msg_type;
    char text[MAX_TEXT];
};

// Function to create the message queue
int create_message_queue() {
    key_t key = ftok("romeo_juliet.c", 65);
    int msgid = msgget(key, 0666 | IPC_CREAT);
    return msgid;
}

// Function for Romeo to send a message to Juliet
void romeo_send(int msgid) {
    struct message msg;
    msg.msg_type = 1;  // Type for Juliet

    // Romeo's love declarations
    while (1) {
        printf("Romeo: Enter your declaration of love (type 'exit' to quit): ");
        fgets(msg.text, MAX_TEXT, stdin);
        msg.text[strcspn(msg.text, "\n")] = '\0'; // Remove newline character

        if (strcmp(msg.text, "exit") == 0) {
            break;
        }

        msgsnd(msgid, &msg, sizeof(msg.text), 0);
        printf("Romeo sent: %s\n", msg.text);
        sleep(1); // Short pause for effect
    }
}

// Function for Juliet to receive a message from Romeo
void juliet_receive(int msgid) {
    struct message msg;

    // Juliet's responses
    while (1) {
        msgrcv(msgid, &msg, sizeof(msg.text), 1, 0);
        printf("Juliet received: %s\n", msg.text);
        
        // Responding with a sweet message
        if (strcmp(msg.text, "exit") == 0) {
            printf("Juliet: Forever in my heart!\n");
            break;
        }

        // Juliet's love message
        printf("Juliet: Oh, Romeo!\n");
        sleep(1); // Short pause for effect
    }
}

// Main function
int main() {
    int msgid = create_message_queue();
    if (msgid < 0) {
        perror("Failed to create message queue");
        exit(EXIT_FAILURE);
    }

    // Forking to create two processes: Romeo and Juliet
    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        // Child process
        juliet_receive(msgid);
    } else {
        // Parent process
        romeo_send(msgid);
        wait(NULL); // Wait for Juliet to finish
        // Clean up the message queue
        msgctl(msgid, IPC_RMID, NULL);
        printf("The message queue has been destroyed. The love story ends here.\n");
    }
    
    return 0;
}