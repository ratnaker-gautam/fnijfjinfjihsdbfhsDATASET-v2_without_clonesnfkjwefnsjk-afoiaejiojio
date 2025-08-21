//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define NUM_LOGS 1000

typedef struct {
    char method[10];
    char url[256];
    char userAgent[128];
    int statusCode;
    char timestamp[32];
} LogEntry;

LogEntry logs[NUM_LOGS];
int logIndex = 0;

void parseLogLine(char *line) {
    char *token;
    sscanf(line, "%s %s %s %s %s %d %s", logs[logIndex].method, logs[logIndex].url, logs[logIndex].userAgent, logs[logIndex].timestamp, logs[logIndex].timestamp + strlen(logs[logIndex].timestamp) + 1, &logs[logIndex].statusCode);
}

int main() {
    FILE *logFile;
    char line[MAX_LINE_LENGTH];

    logFile = fopen("access.log", "r");

    if (logFile == NULL) {
        perror("Error opening log file");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, logFile) != NULL) {
        parseLogLine(line);
        logIndex++;
        if (logIndex >= NUM_LOGS) {
            printf("Log buffer full. Skipping logs.\n");
            break;
        }
    }

    fclose(logFile);

    // Analyze logs here

    int totalRequests = 0;
    int statusCode200 = 0;
    int statusCode404 = 0;

    for (int i = 0; i < logIndex; i++) {
        if (strcmp(logs[i].method, "GET") == 0) {
            totalRequests++;
            if (logs[i].statusCode == 200) {
                statusCode200++;
            } else if (logs[i].statusCode == 404) {
                statusCode404++;
            }
        }
    }

    printf("Total requests: %d\n", totalRequests);
    printf("Status code 200: %d\n", statusCode200);
    printf("Status code 404: %d\n", statusCode404);

    return 0;
}