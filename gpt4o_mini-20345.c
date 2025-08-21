//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 256

// Function to embed a watermark into the message
void embedWatermark(char *message, const char *watermark) {
    int msgLength = strlen(message);
    int waterLength = strlen(watermark);

    for (int i = 0; i < waterLength && i < msgLength; i++) {
        if ((message[i] & 1) == 0) {
            // Embed watermark bit
            message[i] = (message[i] & ~1) | (watermark[i] & 1);
        }
    }
}

// Function to extract watermark from the message
void extractWatermark(const char *message, char *watermark, int waterLength) {
    for (int i = 0; i < waterLength; i++) {
        watermark[i] = (message[i] & 1) + '0'; // Convert bit to char ('0' or '1')
    }
    watermark[waterLength] = '\0'; // Null-terminate the watermark string
}

// Utility function to display a message
void displayMessage(const char *message) {
    printf("Message: %s\n", message);
}

// Utility function to display a watermark
void displayWatermark(const char *watermark) {
    printf("Watermark: %s\n", watermark);
}

// Main function demonstrating the watermark embedding and extraction process
int main() {
    char message[MAX_SIZE];
    char watermark[MAX_SIZE];
    char extractedWatermark[MAX_SIZE];
    
    printf("Enter the original message: ");
    fgets(message, MAX_SIZE, stdin);
    message[strcspn(message, "\n")] = 0; // Remove newline character

    printf("Enter a watermark (binary string): ");
    fgets(watermark, MAX_SIZE, stdin);
    watermark[strcspn(watermark, "\n")] = 0; // Remove newline character

    // Embedding the watermark into the message
    embedWatermark(message, watermark);

    // Display the modified message
    displayMessage(message);

    // Extracting the watermark from the message
    int waterLength = strlen(watermark);
    extractWatermark(message, extractedWatermark, waterLength);

    // Display the extracted watermark
    displayWatermark(extractedWatermark);

    // Check if extraction was successful
    if (strcmp(extractedWatermark, watermark) == 0) {
        printf("Watermark extracted successfully!\n");
    } else {
        printf("Watermark extraction failed.\n");
    }

    return 0;
}