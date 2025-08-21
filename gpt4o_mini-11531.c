//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINES 1000
#define MAX_LINE_LENGTH 256
#define MAX_SPAM_COUNT 5

typedef struct {
    char *spamWords[MAX_SPAM_COUNT];
    int spamWordCount;
} SpamDictionary;

typedef struct {
    char *lines[MAX_LINES];
    int lineCount;
} MessageCollection;

// Function to initialize spam dictionary with common spam indicators
void initSpamDictionary(SpamDictionary *dict) {
    dict->spamWordCount = 0;
    
    dict->spamWords[dict->spamWordCount++] = "free";
    dict->spamWords[dict->spamWordCount++] = "win";
    dict->spamWords[dict->spamWordCount++] = "winner";
    dict->spamWords[dict->spamWordCount++] = "cash";
    dict->spamWords[dict->spamWordCount++] = "guarantee";
}

// Function to read messages from standard input
void readMessages(MessageCollection *messages) {
    messages->lineCount = 0;
    char buffer[MAX_LINE_LENGTH];
    
    printf("Enter messages (type 'END' to stop):\n");
    while (messages->lineCount < MAX_LINES) {
        fgets(buffer, sizeof(buffer), stdin);
        if (strncmp(buffer, "END", 3) == 0)
            break;
        
        messages->lines[messages->lineCount] = strdup(buffer);
        messages->lineCount++;
    }
}

// Function to check if a word is spam
bool isSpamWord(const char *word, SpamDictionary *dict) {
    for (int i = 0; i < dict->spamWordCount; i++) {
        if (strcasecmp(word, dict->spamWords[i]) == 0) {
            return true;
        }
    }
    return false;
}

// Function to detect spam in the given message
void detectSpamInMessage(const char *message, SpamDictionary *dict) {
    char *token;
    char tempMessage[MAX_LINE_LENGTH];
    strcpy(tempMessage, message);
    
    token = strtok(tempMessage, " \n");
    int spamCount = 0;

    while (token != NULL) {
        // Convert token to lowercase for comparison
        if (isSpamWord(token, dict)) {
            spamCount++;
        }
        token = strtok(NULL, " \n");
    }

    if (spamCount > 0) {
        printf("Spam detected in message: '%s' (Count: %d)\n", message, spamCount);
    }
}

// Main function
int main() {
    SpamDictionary spamDict;
    MessageCollection messages;

    initSpamDictionary(&spamDict);
    readMessages(&messages);

    printf("\nAnalyzing messages for spam...\n");
    for (int i = 0; i < messages.lineCount; i++) {
        detectSpamInMessage(messages.lines[i], &spamDict);
        free(messages.lines[i]);
    }

    printf("Analysis complete.\n");
    return 0;
}