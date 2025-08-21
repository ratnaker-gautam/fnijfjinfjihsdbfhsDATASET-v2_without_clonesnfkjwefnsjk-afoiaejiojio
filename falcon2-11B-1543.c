//Falcon2-11B DATASET v1.0 Category: Spam Detection System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to detect spam messages
int detectSpam(char* message) {
    // Initialize variables
    int count = 0;
    int spamCount = 0;

    // Split the message into words
    char* words[100];
    int numWords = 0;
    char* word = strtok(message, " ");
    while (word!= NULL) {
        words[numWords++] = word;
        word = strtok(NULL, " ");
    }

    // Check for spam words
    for (int i = 0; i < numWords; i++) {
        if (strstr(words[i], "buy now") || strstr(words[i], "click here") || strstr(words[i], "free offer") || strstr(words[i], "limited time offer")) {
            spamCount++;
        }
    }

    // Calculate spam score
    float spamScore = (float)spamCount / (float)numWords;

    // Check if spam score is above a certain threshold
    if (spamScore > 0.1) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    // Read input message
    char message[100];
    printf("Enter a message: ");
    fgets(message, sizeof(message), stdin);

    // Detect spam
    int isSpam = detectSpam(message);

    // Print result
    if (isSpam == 1) {
        printf("This is a spam message.\n");
    } else {
        printf("This is not a spam message.\n");
    }

    return 0;
}