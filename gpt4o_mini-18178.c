//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LOG_SIZE 1024
#define MAX_MSG_SIZE 256
#define MAX_MSG_COUNT 100

typedef struct {
    char message[MAX_MSG_SIZE];
    int count;
} LogMessage;

LogMessage logMessages[MAX_MSG_COUNT];
int messageCount = 0;

void addMessage(const char *msg) {
    for (int i = 0; i < messageCount; i++) {
        if (strcmp(logMessages[i].message, msg) == 0) {
            logMessages[i].count++;
            return;
        }
    }
    strncpy(logMessages[messageCount].message, msg, MAX_MSG_SIZE);
    logMessages[messageCount].count = 1;
    messageCount++;
}

double calculateEntropy() {
    double entropy = 0.0;
    int totalMessages = 0;

    for (int i = 0; i < messageCount; i++) {
        totalMessages += logMessages[i].count;
    }

    for (int i = 0; i < messageCount; i++) {
        double probability = (double)logMessages[i].count / totalMessages;
        if (probability > 0) {
            entropy -= probability * log2(probability);
        }
    }
    return entropy;
}

void printLogAnalysis() {
    printf("Log Message Analysis:\n");
    printf("-----------------------\n");
    for (int i = 0; i < messageCount; i++) {
        printf("Message: '%s' - Count: %d\n", logMessages[i].message, logMessages[i].count);
    }
    double entropy = calculateEntropy();
    printf("-----------------------\n");
    printf("Shannon Entropy: %.4f bits\n", entropy);
}

void processLogFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open log file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LOG_SIZE];
    while (fgets(line, sizeof(line), file)) {
        // Remove the newline character from the end, if present
        line[strcspn(line, "\n")] = '\0';

        addMessage(line);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <logfile>\n", argv[0]);
        return EXIT_FAILURE;
    }

    processLogFile(argv[1]);
    printLogAnalysis();

    return EXIT_SUCCESS;
}