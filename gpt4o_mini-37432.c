//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: mathematical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_MESSAGES 1000
#define MAX_LENGTH 256
#define SPAM_THRESHOLD 5

typedef struct {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    int count;
} MessageDatabase;

typedef struct {
    char word[MAX_LENGTH];
    int occurrences;
} WordFrequency;

void initDatabase(MessageDatabase *db) {
    db->count = 0;
}

bool isSpamWord(const char *word) {
    const char *spamWords[] = {"free", "win", "money", "click", "subscribe", "buy", "now"};
    const int spamWordsCount = sizeof(spamWords) / sizeof(spamWords[0]);
    
    for (int i = 0; i < spamWordsCount; i++) {
        if (strcasecmp(word, spamWords[i]) == 0) {
            return true;
        }
    }
    return false;
}

void addMessage(MessageDatabase *db, const char *message) {
    if (db->count < MAX_MESSAGES) {
        strncpy(db->messages[db->count], message, MAX_LENGTH - 1);
        db->messages[db->count][MAX_LENGTH - 1] = '\0'; // Ensure null termination
        db->count++;
    } else {
        printf("Database is full. Cannot add more messages.\n");
    }
}

void analyzeMessages(const MessageDatabase *db, WordFrequency wordFrequencies[]) {
    for (int i = 0; i < db->count; i++) {
        char *token = strtok(db->messages[i], " ");
        while (token != NULL) {
            if (isSpamWord(token)) {
                for (int j = 0; j < MAX_MESSAGES; j++) {
                    if (strcmp(wordFrequencies[j].word, token) == 0) {
                        wordFrequencies[j].occurrences++;
                        break;
                    }
                    if (wordFrequencies[j].occurrences == 0) {
                        strncpy(wordFrequencies[j].word, token, MAX_LENGTH);
                        wordFrequencies[j].occurrences = 1;
                        break;
                    }
                }
            }
            token = strtok(NULL, " ");
        }
    }
}

void displaySpamAnalysis(const WordFrequency wordFrequencies[]) {
    printf("\nSpam Word Frequency Distribution:\n");
    printf("----------------------------------------\n");
    printf("%-15s | %s\n", "Word", "Occurrences");
    printf("----------------------------------------\n");
    int totalSpamCount = 0;

    for (int i = 0; i < MAX_MESSAGES; i++) {
        if (wordFrequencies[i].occurrences > 0) {
            printf("%-15s | %d\n", wordFrequencies[i].word, wordFrequencies[i].occurrences);
            totalSpamCount += wordFrequencies[i].occurrences;
        }
    }
    
    printf("----------------------------------------\n");
    printf("Total Spam Occurrences: %d\n", totalSpamCount);
}

bool isSpamMessage(const MessageDatabase *db) {
    int spamMessageCount = 0;
    
    for (int i = 0; i < db->count; i++) {
        int wordSpamCount = 0;
        char *token = strtok(db->messages[i], " ");
        
        while (token != NULL) {
            if (isSpamWord(token)) {
                wordSpamCount++;
            }
            token = strtok(NULL, " ");
        }
        
        if (wordSpamCount >= SPAM_THRESHOLD) {
            spamMessageCount++;
        }
    }
    
    return spamMessageCount > 0;
}

int main() {
    MessageDatabase db;
    WordFrequency wordFrequencies[MAX_MESSAGES] = {{"", 0}};
    
    initDatabase(&db);
    
    // Simulated messages
    addMessage(&db, "Win a free iPhone now!");
    addMessage(&db, "Congratulations! You have won a free gift!");
    addMessage(&db, "This is not a spam message.");
    addMessage(&db, "Buy now and get discounts!");
    addMessage(&db, "Click here to subscribe to our newsletter.");
    addMessage(&db, "Your account has been secured.");
    addMessage(&db, "Limited offer! Free money for you!");
    addMessage(&db, "Unlock your free trial!");
    addMessage(&db, "Don’t miss out on this saving opportunity!");
    addMessage(&db, "This is indeed a spam message with too many spam words.");

    analyzeMessages(&db, wordFrequencies);
    
    displaySpamAnalysis(wordFrequencies);
    
    if (isSpamMessage(&db)) {
        printf("Alert: The message database contains spam messages!\n");
    } else {
        printf("No spam detected in the message database.\n");
    }
    
    return 0;
}