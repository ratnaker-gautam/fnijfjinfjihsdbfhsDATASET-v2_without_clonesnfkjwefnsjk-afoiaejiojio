//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define MAX_MESSAGE_LENGTH 256

typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    time_t timestamp;
} LogEntry;

typedef struct {
    LogEntry entries[MAX_LOG_ENTRIES];
    int count;
} Log;

typedef struct {
    char* keyword;
    int threshold;
} Rule;

Log intrusionLog;

// Function to initialize the log
void initLog() {
    intrusionLog.count = 0;
}

// Function to add an entry to the log
void addLogEntry(const char* message) {
    if (intrusionLog.count < MAX_LOG_ENTRIES) {
        strcpy(intrusionLog.entries[intrusionLog.count].message, message);
        intrusionLog.entries[intrusionLog.count].timestamp = time(NULL);
        intrusionLog.count++;
    } else {
        printf("Log is full! Cannot add more entries.\n");
    }
}

// Function to display the log
void displayLog() {
    printf("\n--- Intrusion Detection Log ---\n");
    for (int i = 0; i < intrusionLog.count; i++) {
        printf("%s - %s", ctime(&intrusionLog.entries[i].timestamp), intrusionLog.entries[i].message);
    }
}

// Function to check for intrusions based on rules
void checkForIntrusion(char* message, Rule* rules, int ruleCount) {
    for (int i = 0; i < ruleCount; i++) {
        if (strstr(message, rules[i].keyword) != NULL) {
            addLogEntry(message);
            printf("Intrusion detected! Rule triggered: %s, Message: %s\n", rules[i].keyword, message);
            return;
        }
    }
    printf("No intrusion detected for message: %s\n", message);
}

int main() {
    initLog();

    Rule rules[3] = {
        {"malware", 1},
        {"unauthorized", 1},
        {"attack", 1}
    };

    char inputMessage[MAX_MESSAGE_LENGTH];
    while (1) {
        printf("Enter a message to check for intrusions (type 'exit' to quit): ");
        fgets(inputMessage, MAX_MESSAGE_LENGTH, stdin);
        inputMessage[strcspn(inputMessage, "\n")] = 0; // Remove newline

        if (strcmp(inputMessage, "exit") == 0) {
            break;
        }

        checkForIntrusion(inputMessage, rules, 3);
        displayLog();
    }

    printf("Exiting the Intrusion Detection System.\n");
    return 0;
}