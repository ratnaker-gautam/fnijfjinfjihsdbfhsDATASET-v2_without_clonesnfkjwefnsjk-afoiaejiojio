//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

#define MAX_RULES 100
#define MAX_LOG_ENTRIES 1000
#define MAX_RULE_LENGTH 100
#define MAX_LOG_ENTRY_LENGTH 200

typedef struct {
    char *pattern;
    char *action;
} Rule;

typedef struct {
    time_t timestamp;
    char ip[16];
    char url[MAX_LOG_ENTRY_LENGTH];
} LogEntry;

int numRules = 0;
Rule rules[MAX_RULES];
int numLogEntries = 0;
LogEntry log[MAX_LOG_ENTRIES];

void addRule(char *pattern, char *action) {
    if (numRules >= MAX_RULES) {
        printf("Error: Maximum number of rules exceeded.\n");
        return;
    }

    rules[numRules].pattern = strdup(pattern);
    rules[numRules].action = strdup(action);

    numRules++;
}

void logEntry(char *ip, char *url) {
    if (numLogEntries >= MAX_LOG_ENTRIES) {
        printf("Error: Maximum number of log entries exceeded.\n");
        return;
    }

    strncpy(log[numLogEntries].ip, ip, 16);
    strncpy(log[numLogEntries].url, url, MAX_LOG_ENTRY_LENGTH);

    log[numLogEntries].timestamp = time(NULL);
    numLogEntries++;
}

void processLog() {
    for (int i = 0; i < numLogEntries; i++) {
        for (int j = 0; j < numRules; j++) {
            if (strstr(log[i].url, rules[j].pattern)) {
                printf("Rule %d matched for entry %d: %s\n", j+1, i+1, rules[j].action);
            }
        }
    }
}

int main() {
    addRule(".*admin.*", "Block access");
    addRule(".*Romeo.*", "Allow access");
    addRule(".*Juliet.*", "Allow access");

    logEntry("192.168.0.1", "http://example.com/admin");
    logEntry("192.168.0.2", "http://example.com/Romeo");
    logEntry("192.168.0.3", "http://example.com/Juliet");

    processLog();

    return 0;
}