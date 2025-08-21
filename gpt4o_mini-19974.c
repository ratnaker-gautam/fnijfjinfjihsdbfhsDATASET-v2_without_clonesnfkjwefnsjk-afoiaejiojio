//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check if the message is spam
int isSpam(char *message) {
    char *spamKeywords[] = {"win", "buy", "free", "limited", "click here", "subscribe", "urgent", "offer", "prize", "won"};
    int spamCount = 0;

    for (int i = 0; i < sizeof(spamKeywords) / sizeof(spamKeywords[0]); i++) {
        if (strstr(message, spamKeywords[i]) != NULL) {
            spamCount++;
        }
    }

    // If more than 2 keywords are found, classify as spam
    return spamCount > 2;
}

// Function to read messages from a file
int readMessages(const char *filename, char messages[][MAX_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return 0;
    }

    int count = 0;
    while (count < MAX_MESSAGES && fgets(messages[count], MAX_LENGTH, file)) {
        messages[count][strcspn(messages[count], "\n")] = '\0'; // Remove newline
        count++;
    }

    fclose(file);
    return count;
}

// Function to write spam messages to a file
void writeSpamMessages(const char *filename, char messages[][MAX_LENGTH], int spamIndices[], int spamCount) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Could not open output file");
        return;
    }

    for (int i = 0; i < spamCount; i++) {
        fprintf(file, "%s\n", messages[spamIndices[i]]);
    }

    fclose(file);
}

// Main function
int main() {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    int spamIndices[MAX_MESSAGES];
    int totalMessages, spamDetected = 0;

    totalMessages = readMessages("messages.txt", messages);

    printf("Analyzing %d messages for spam...\n\n", totalMessages);

    for (int i = 0; i < totalMessages; i++) {
        char lowerCaseMessage[MAX_LENGTH];
        strcpy(lowerCaseMessage, messages[i]);
        toLowerCase(lowerCaseMessage);

        if (isSpam(lowerCaseMessage)) {
            printf("Spam detected: %s\n", messages[i]);
            spamIndices[spamDetected++] = i;
        } else {
            printf("Not spam: %s\n", messages[i]);
        }
    }

    if (spamDetected > 0) {
        writeSpamMessages("spam_messages.txt", messages, spamIndices, spamDetected);
        printf("\nSpam messages have been written to spam_messages.txt\n");
    } else {
        printf("\nNo spam messages detected.\n");
    }

    return 0;
}