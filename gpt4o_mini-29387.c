//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_MESSAGES 1000
#define UNIQUE_MESSAGE_SIZE 512

typedef struct {
    char message[UNIQUE_MESSAGE_SIZE];
    int count;
} LogMessage;

LogMessage logMessages[MAX_MESSAGES];
int uniqueMessageCount = 0;

void addLogMessage(const char *logLine) {
    // Check if the message already exists
    for (int i = 0; i < uniqueMessageCount; i++) {
        if (strcmp(logMessages[i].message, logLine) == 0) {
            logMessages[i].count++;
            return;
        }
    }
    
    // If not, add new log message
    if (uniqueMessageCount < MAX_MESSAGES) {
        strcpy(logMessages[uniqueMessageCount].message, logLine);
        logMessages[uniqueMessageCount].count = 1;
        uniqueMessageCount++;
    } else {
        printf("Maximum unique log messages reached: %d\n", MAX_MESSAGES);
    }
}

void printLogStatistics() {
    printf("Log Analysis Result:\n");
    printf("Total unique messages: %d\n", uniqueMessageCount);
    
    for (int i = 0; i < uniqueMessageCount; i++) {
        printf("Message: \"%s\" - Occurrences: %d\n", logMessages[i].message, logMessages[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <logfile>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *logFile = fopen(argv[1], "r");
    if (logFile == NULL) {
        perror("Could not open log file");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), logFile)) {
        // Removing newline character
        line[strcspn(line, "\n")] = 0;
        addLogMessage(line);
    }

    fclose(logFile);
    
    printLogStatistics();
    
    return EXIT_SUCCESS;
}