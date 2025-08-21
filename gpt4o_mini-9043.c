//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_MESSAGES 100
#define MESSAGE_LENGTH 256
#define CHANNELS 10

// Structure for a message in a communication channel
typedef struct {
    int senderID;
    char text[MESSAGE_LENGTH];
    time_t timestamp;
} Message;

// Structure for a communication channel
typedef struct {
    int channelID;
    Message messages[MAX_MESSAGES];
    int messageCount;
} Channel;

// Function prototypes
void sendMessage(Channel *channel, int senderID, const char *text);
void printMessages(Channel *channel);
void simulateCommunication(int numChannels, int numMessages);
void clearChannel(Channel *channel);

int main() {
    int numChannels = 5;
    int numMessages = 10;

    // Simulate communication across channels
    simulateCommunication(numChannels, numMessages);
    
    return 0;
}

void sendMessage(Channel *channel, int senderID, const char *text) {
    if (channel->messageCount < MAX_MESSAGES) {
        Message newMessage;
        newMessage.senderID = senderID;
        strncpy(newMessage.text, text, MESSAGE_LENGTH);
        newMessage.timestamp = time(NULL);
        
        channel->messages[channel->messageCount] = newMessage;
        channel->messageCount++;
        printf("Sender %d: Sent message \"%s\" to Channel %d\n", senderID, text, channel->channelID);
    } else {
        printf("Channel %d is full. Message not sent.\n", channel->channelID);
    }
}

void printMessages(Channel *channel) {
    printf("\nMessages in Channel %d:\n", channel->channelID);
    for (int i = 0; i < channel->messageCount; i++) {
        Message msg = channel->messages[i];
        char timeStr[20];
        struct tm *tm_info = localtime(&msg.timestamp);
        strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M:%S", tm_info);
        printf("[%s] Sender %d: %s\n", timeStr, msg.senderID, msg.text);
    }
}

void simulateCommunication(int numChannels, int numMessages) {
    Channel channels[CHANNELS];

    // Initialize communication channels
    for (int i = 0; i < numChannels; i++) {
        channels[i].channelID = i + 1; // Channel IDs start at 1
        channels[i].messageCount = 0;
    }

    // Randomly simulate sending messages
    srand(time(NULL));
    const char *sampleMessages[] = {
        "Hello, World!",
        "This is a test message.",
        "C programming is fun!",
        "Simulation of communication.",
        "Keep coding and stay positive.",
        "Data structures are important.",
        "Understanding algorithms is key.",
        "Good luck with your projects!",
        "C is a powerful language.",
        "Shannon's work laid the foundation."
    };

    for (int i = 0; i < numMessages; i++) {
        int channelID = rand() % numChannels;
        int senderID = rand() % 5 + 1; // 5 different senders
        const char *messageText = sampleMessages[rand() % (sizeof(sampleMessages) / sizeof(sampleMessages[0]))];
        
        sendMessage(&channels[channelID], senderID, messageText);
    }

    // Print all messages from each channel
    for (int i = 0; i < numChannels; i++) {
        printMessages(&channels[i]);
    }
}

void clearChannel(Channel *channel) {
    channel->messageCount = 0;
    printf("Cleared messages from Channel %d\n", channel->channelID);
}