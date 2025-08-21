//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_SIZE 256
#define LOG_FILE "/var/log/syslog"  // Change to the log you want to monitor
#define KEYWORDS_FILE "keywords.txt"

void loadKeywords(char keywords[][BUFFER_SIZE], int *count) {
    FILE *file = fopen(KEYWORDS_FILE, "r");
    if (!file) {
        perror("Could not open keywords file");
        exit(EXIT_FAILURE);
    }

    *count = 0;
    while (fgets(keywords[*count], BUFFER_SIZE, file) != NULL) {
        keywords[*count][strcspn(keywords[*count], "\n")] = 0; // Removing newline
        (*count)++;
    }

    fclose(file);
}

void monitorLogs(const char keywords[][BUFFER_SIZE], int keywordCount) {
    FILE *file = fopen(LOG_FILE, "r");
    if (!file) {
        perror("Could not open log file");
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    printf("Monitoring log file for intrusion...\n");
    while (fgets(buffer, BUFFER_SIZE, file)) {
        for (int i = 0; i < keywordCount; i++) {
            if (strstr(buffer, keywords[i])) {
                printf("Alert! Found keyword '%s' in log: %s", keywords[i], buffer);
            }
        }
        usleep(500000);  // Sleep for 500ms before checking the next line
    }

    fclose(file);
}

int main() {
    char keywords[10][BUFFER_SIZE]; // Adjust size according to expected keywords
    int keywordCount;

    loadKeywords(keywords, &keywordCount);
    monitorLogs(keywords, keywordCount);

    return 0;
}