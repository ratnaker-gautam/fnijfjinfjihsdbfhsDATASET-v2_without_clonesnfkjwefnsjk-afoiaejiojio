//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MESSAGE_LENGTH 256
#define MAX_COMPRESSED_LENGTH 128

// Structure to hold the original message and its compressed version
typedef struct {
    char original[MAX_MESSAGE_LENGTH];
    char compressed[MAX_COMPRESSED_LENGTH];
} Message;

// Function to compress the message using a basic run-length encoding technique
void compress_message(Message *msg) {
    int count, j = 0;
    size_t length = strlen(msg->original);
    
    for (int i = 0; i < length; i++) {
        // Count occurrences of the same character
        count = 1;
        while (i + 1 < length && msg->original[i] == msg->original[i + 1]) {
            count++;
            i++;
        }
        // Save the character and its count in compressed
        if (count > 1) {
            j += sprintf(msg->compressed + j, "%c%d", msg->original[i], count);
        } else {
            msg->compressed[j++] = msg->original[i];
        }
    }
    msg->compressed[j] = '\0'; // Null-terminate the compressed string
}

// Function to read messages from the survivors (simulated input)
void read_survivor_messages(Message *msg) {
    printf("Incoming survivor message (up to %d characters):\n", MAX_MESSAGE_LENGTH - 1);
    fgets(msg->original, MAX_MESSAGE_LENGTH, stdin);
    
    // Remove newline character if exists
    msg->original[strcspn(msg->original, "\n")] = 0; 
}

// Function to display the original and compressed message
void display_result(const Message *msg) {
    printf("Original Message: %s\n", msg->original);
    printf("Compressed Message: %s\n", msg->compressed);
}

int main() {
    // Setting up a message container in the wasteland
    Message survivorMessage;
    survivorMessage.compressed[0] = '\0'; // Initialize as empty
    
    // Read the message from survivors
    read_survivor_messages(&survivorMessage);

    // Compress the survivor's message
    compress_message(&survivorMessage);

    // Display the results of the compression
    display_result(&survivorMessage);

    return 0;
}