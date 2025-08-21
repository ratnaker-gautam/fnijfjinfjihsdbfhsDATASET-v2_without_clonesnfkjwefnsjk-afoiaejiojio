//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LOG_LENGTH 256
#define MAX_KEYWORDS 10
#define THRESHOLD 3
#define LOG_FILE "/var/log/syslog"  // Change as necessary for your system.
#define SLEEP_INTERVAL 5  // Time in seconds between checks

// Structure to hold keyword and its count
typedef struct {
    char keyword[MAX_LOG_LENGTH];
    int count;
} KeywordCount;

// Function to initialize keyword counts
void initKeywords(KeywordCount *kw, char keywords[][MAX_LOG_LENGTH], int count) {
    for (int i = 0; i < count; i++) {
        strcpy(kw[i].keyword, keywords[i]);
        kw[i].count = 0;
    }
}

// Function to check logs for keywords
void checkLogs(KeywordCount *kw, int keywordCount) {
    FILE *fp;
    char line[MAX_LOG_LENGTH];
    
    // Open the log file for reading
    fp = fopen(LOG_FILE, "r");
    if (fp == NULL) {
        perror("Failed to open log file");
        return;
    }

    // Clear the keyword counts before checking
    for (int i = 0; i < keywordCount; i++) {
        kw[i].count = 0;
    }

    // Read logs line by line
    while (fgets(line, sizeof(line), fp)) {
        for (int i = 0; i < keywordCount; i++) {
            if (strstr(line, kw[i].keyword) != NULL) {
                kw[i].count++;
            }
        }
    }

    fclose(fp);
}

// Function to alert if any keyword exceeds threshold
void alertKeywords(KeywordCount *kw, int keywordCount) {
    for (int i = 0; i < keywordCount; i++) {
        if (kw[i].count > THRESHOLD) {
            printf("ALERT: Keyword '%s' found %d times in logs.\n", kw[i].keyword, kw[i].count);
        }
    }
}

int main() {
    // Define keywords to monitor
    char keywords[MAX_KEYWORDS][MAX_LOG_LENGTH] = {
        "failed password",
        "authentication failure",
        "invalid user",
        "root",
        "unauthorized",
        "intrusion",
        "attack",
        "malware",
        "virus",
        "hack"
    };

    KeywordCount kw[MAX_KEYWORDS];
    initKeywords(kw, keywords, MAX_KEYWORDS);

    // Running indefinitely to monitor logs
    while (1) {
        checkLogs(kw, MAX_KEYWORDS);
        alertKeywords(kw, MAX_KEYWORDS);
        sleep(SLEEP_INTERVAL);
    }

    return 0;
}