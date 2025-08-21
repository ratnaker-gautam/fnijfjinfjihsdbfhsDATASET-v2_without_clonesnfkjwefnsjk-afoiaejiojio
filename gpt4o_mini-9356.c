//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/types.h>
#include <sys/msg.h>
#include <time.h>

#define MESSAGE_SIZE 128

// Define our message structure
struct msg {
    long msg_type; // Message type, can be used for prioritization
    char text[MESSAGE_SIZE]; // The message text
};

// Function to create message queue
int create_message_queue() {
    key_t key = ftok("msgfile", 65); // Create a unique key
    int msgid = msgget(key, 0666 | IPC_CREAT); // Create message queue
    return msgid;
}

// Sender process
void sender_process(int msgid) {
    struct msg message;
    message.msg_type = 1; // Set the message type

    const char *messages[] = {
        "🌞 Hello! What a bright day to send messages!",
        "🎉 Let's celebrate communication!",
        "😊 Sending good vibes your way!",
        "🌈 May your day be as colorful as this message!",
        "✨ Always remember: You are amazing!",
        "🍀 Good luck with your day!",
        "🥳 Keep up the great work, friend!",
        "❤️ Spread love and kindness wherever you go!",
        "🤗 A hug from me to you!",
        "🌼 Let’s keep the positivity flowing!"
    };

    srand(time(0)); // Seed for random generator

    for (int i = 0; i < 10; ++i) {
        strcpy(message.text, messages[rand() % 10]); // Random message
        msgsnd(msgid, &message, sizeof(message.text), 0); // Send message
        printf("Sender: Sent message: %s\n", message.text);
        sleep(1); // Wait for a second before sending next
    }

    // Send termination message
    message.msg_type = 2; // Different message type for termination
    strcpy(message.text, "END");
    msgsnd(msgid, &message, sizeof(message.text), 0); // Send termination
}

// Receiver process
void receiver_process(int msgid) {
    struct msg message;

    while (1) {
        msgrcv(msgid, &message, sizeof(message.text), 0, 0); // Receive message
        
        if (message.msg_type == 2 && strcmp(message.text, "END") == 0) {
            printf("Receiver: Received termination message. Ending the cheerful chat!\n");
            break;
        }
        
        printf("Receiver: Received message: %s\n", message.text);
    }
}

int main() {
    int msgid = create_message_queue(); // Create message queue
    if (msgid == -1) {
        perror("Failed to create message queue");
        return EXIT_FAILURE;
    }

    printf("💌 Welcome to our Happy Message Exchange! 💌\n");

    pid_t pid = fork(); // Create a child process

    if (pid < 0) {
        perror("Fork failed");
        return EXIT_FAILURE;
    } else if (pid == 0) {
        // Child process runs the sender
        sender_process(msgid);
    } else {
        // Parent process runs the receiver
        receiver_process(msgid);
        wait(NULL); // Wait for child process to complete
        msgctl(msgid, IPC_RMID, NULL); // Remove the message queue
        printf("🥳 Message queue removed. Have a wonderful day! 🥳\n");
    }

    return EXIT_SUCCESS;
}