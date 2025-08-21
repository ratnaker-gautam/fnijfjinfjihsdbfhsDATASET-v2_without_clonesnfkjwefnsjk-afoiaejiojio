//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

typedef struct {
    char message[MAX_LENGTH];
} Message;

typedef struct {
    Message messages[MAX_MESSAGES];
    int count;
} MessageList;

void initMessageList(MessageList *list) {
    list->count = 0;
}

void addMessage(MessageList *list, const char *msg) {
    if (list->count < MAX_MESSAGES) {
        strncpy(list->messages[list->count].message, msg, MAX_LENGTH - 1);
        list->messages[list->count].message[MAX_LENGTH - 1] = '\0'; // null-terminate
        list->count++;
    } else {
        printf("Message list is full!\n");
    }
}

int isSpam(const char *msg) {
    const char *spamKeywords[] = {
        "win", "free", "discount", "click", "urgent", "call now", "exclusive"
    };
    int spamFound = 0;

    for (int i = 0; i < sizeof(spamKeywords) / sizeof(spamKeywords[0]); i++) {
        if (strstr(msg, spamKeywords[i]) != NULL) {
            spamFound = 1;
            break;
        }
    }

    return spamFound;
}

void analyzeMessages(MessageList *list) {
    for (int i = 0; i < list->count; i++) {
        if (isSpam(list->messages[i].message)) {
            printf("Spam message detected: %s\n", list->messages[i].message);
        } else {
            printf("Safe message: %s\n", list->messages[i].message);
        }
    }
}

void loadMessagesFromFile(MessageList *list, const char *fileName) {
    FILE *file = fopen(fileName, "r");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    char buffer[MAX_LENGTH];
    while (fgets(buffer, sizeof(buffer), file) && list->count < MAX_MESSAGES) {
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
        addMessage(list, buffer);
    }
    
    fclose(file);
}

void saveSpamReportToFile(const char *filename, MessageList *spamList) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Could not open report file");
        return;
    }

    for (int i = 0; i < spamList->count; i++) {
        fprintf(file, "Spam message detected: %s\n", spamList->messages[i].message);
    }

    fclose(file);
}

void generateReport(MessageList *list) {
    MessageList spamList;
    initMessageList(&spamList);

    for (int i = 0; i < list->count; i++) {
        if (isSpam(list->messages[i].message)) {
            addMessage(&spamList, list->messages[i].message);
        }
    }

    if (spamList.count > 0) {
        saveSpamReportToFile("spam_report.txt", &spamList);
    } else {
        printf("No spam messages found.\n");
    }
}

int main() {
    MessageList messages;
    initMessageList(&messages);

    printf("Loading messages from file...\n");
    loadMessagesFromFile(&messages, "messages.txt");

    printf("Analyzing messages...\n");
    analyzeMessages(&messages);

    printf("Generating spam report...\n");
    generateReport(&messages);

    return 0;
}