//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LINE_LENGTH 256

// Function prototypes
void analyzeLogs(const char *filename);
void checkForIntrusions(char logs[MAX_LINES][MAX_LINE_LENGTH], int lineCount);
void printSuspiciousActivity(int count, const char *suspiciousActivity[]);

int main() {
    const char *filename = "network_logs.txt";
    analyzeLogs(filename);
    return 0;
}

void analyzeLogs(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char logs[MAX_LINES][MAX_LINE_LENGTH];
    int lineCount = 0;

    while (fgets(logs[lineCount], MAX_LINE_LENGTH, file) != NULL && lineCount < MAX_LINES) {
        lineCount++;
    }
    fclose(file);
    
    checkForIntrusions(logs, lineCount);
}

void checkForIntrusions(char logs[MAX_LINES][MAX_LINE_LENGTH], int lineCount) {
    const char *suspiciousActivity[10] = {
        "Failed login attempt",
        "Multiple login attempts",
        "Accessing sensitive files",
        "Running unknown processes",
        "Unusual outbound traffic",
        "Accessing admin panel",
        "Using deprecated protocols",
        "Password change requests",
        "Account lockout",
        "SSH login from unknown IP"
    };

    int suspiciousCounter[10] = {0};

    for (int i = 0; i < lineCount; i++) {
        for (int j = 0; j < 10; j++) {
            if (strstr(logs[i], suspiciousActivity[j]) != NULL) {
                suspiciousCounter[j]++;
                printf("Suspicious activity detected: %s | Log: %s", suspiciousActivity[j], logs[i]);
            }
        }
    }

    printSuspiciousActivity(lineCount, suspiciousActivity);
}

void printSuspiciousActivity(int count, const char *suspiciousActivity[]) {
    printf("\nSummary of suspicious activities detected:\n");
    for (int i = 0; i < 10; i++) {
        printf("%s: %d occurrences\n", suspiciousActivity[i], count);
    }
}