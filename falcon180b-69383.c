//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 1000

enum {
    LOG_ENTRY_TYPE_CONNECTION_REQUEST,
    LOG_ENTRY_TYPE_CONNECTION_RESPONSE,
    LOG_ENTRY_TYPE_DATA_TRANSFER,
    LOG_ENTRY_TYPE_ERROR,
};

typedef struct {
    int type;
    char data[MAX_LOG_ENTRY_LENGTH];
} LogEntry;

LogEntry logEntries[MAX_LOG_ENTRIES];
int numLogEntries = 0;

void addLogEntry(int type, char* data) {
    if (numLogEntries >= MAX_LOG_ENTRIES) {
        printf("Log is full! Cannot add more entries.\n");
        return;
    }

    LogEntry entry = {type, data};
    logEntries[numLogEntries++] = entry;
}

void printLog() {
    printf("Log:\n");
    for (int i = 0; i < numLogEntries; i++) {
        LogEntry entry = logEntries[i];
        printf("Type: %d, Data: %s\n", entry.type, entry.data);
    }
}

int main() {
    addLogEntry(LOG_ENTRY_TYPE_CONNECTION_REQUEST, "Connection request received");
    addLogEntry(LOG_ENTRY_TYPE_CONNECTION_RESPONSE, "Connection response sent");
    addLogEntry(LOG_ENTRY_TYPE_DATA_TRANSFER, "Data transfer completed");
    addLogEntry(LOG_ENTRY_TYPE_ERROR, "Error occurred: Connection lost");

    printLog();

    return 0;
}