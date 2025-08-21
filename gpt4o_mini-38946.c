//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGE_LENGTH 1024
#define MAX_SPAM_WORDS 100
#define MAX_WORD_LENGTH 50

// Structure to hold spam words and their frequencies
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} SpamWord;

// List of spam words
SpamWord spamWords[MAX_SPAM_WORDS];
int spamWordCount = 0;

// Function to read spam words from a file
void loadSpamWords(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening spam words file");
        exit(EXIT_FAILURE);
    }
    
    while (fscanf(file, "%49s", spamWords[spamWordCount].word) == 1) {
        spamWords[spamWordCount].frequency = 0;
        spamWordCount++;
        if (spamWordCount >= MAX_SPAM_WORDS) {
            break; // Prevent overflow
        }
    }
    fclose(file);
}

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

// Function to check for spam in the message
int checkSpam(const char *message) {
    char tempMessage[MAX_MESSAGE_LENGTH];
    strncpy(tempMessage, message, MAX_MESSAGE_LENGTH);
    toLowerCase(tempMessage);
    
    char *token = strtok(tempMessage, " ");
    while (token != NULL) {
        for (int i = 0; i < spamWordCount; i++) {
            if (strcmp(token, spamWords[i].word) == 0) {
                spamWords[i].frequency++;
            }
        }
        token = strtok(NULL, " ");
    }

    // Count the total number of spam words found
    int spamCount = 0;
    for (int i = 0; i < spamWordCount; i++) {
        if (spamWords[i].frequency > 0) {
            spamCount++;
        }
    }

    return spamCount;
}

// Function to print spam statistics
void printSpamStatistics() {
    printf("Spam Detection Stats:\n");
    for (int i = 0; i < spamWordCount; i++) {
        if (spamWords[i].frequency > 0) {
            printf("Word: '%s' - Frequency: %d\n", spamWords[i].word, spamWords[i].frequency);
        }
    }
}

// Main function to run the spam detection system
int main() {
    loadSpamWords("spam_words.txt");

    char message[MAX_MESSAGE_LENGTH];
    printf("Enter a message (or type 'exit' to quit):\n");
    
    while (1) {
        printf("\nMessage: ");
        if (!fgets(message, sizeof(message), stdin)) {
            break;
        }
        
        // Remove newline character from fgets
        message[strcspn(message, "\n")] = 0;

        if (strcmp(message, "exit") == 0) {
            break;
        }
        
        int spamCount = checkSpam(message);
        if (spamCount > 0) {
            printf("Warning: The message contains %d spam words.\n", spamCount);
            printSpamStatistics();
        } else {
            printf("The message is clean.\n");
        }
        
        // Reset spam frequencies for the next message
        for (int i = 0; i < spamWordCount; i++) {
            spamWords[i].frequency = 0;
        }
    }
    
    return 0;
}