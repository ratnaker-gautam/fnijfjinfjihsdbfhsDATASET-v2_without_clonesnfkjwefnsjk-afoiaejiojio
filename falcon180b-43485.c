//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1024
#define MAX_LOG_ENTRIES 100

typedef struct {
    time_t timestamp;
    char message[MAX_LOG_SIZE];
} LogEntry;

void log_event(const char *message) {
    LogEntry entry;
    strncpy(entry.message, message, MAX_LOG_SIZE - 1);
    entry.message[MAX_LOG_SIZE - 1] = '\0';
    entry.timestamp = time(NULL);

    FILE *log_file = fopen("event_log.txt", "a");
    if (log_file == NULL) {
        printf("Error: Could not open event log file.\n");
        return;
    }

    fprintf(log_file, "%s - %s\n", ctime(&entry.timestamp), entry.message);
    fclose(log_file);
}

void print_log() {
    FILE *log_file = fopen("event_log.txt", "r");
    if (log_file == NULL) {
        printf("Error: Could not open event log file.\n");
        return;
    }

    int count = 0;
    char line[MAX_LOG_SIZE];
    while (fgets(line, MAX_LOG_SIZE, log_file)!= NULL) {
        printf("%s", line);
        count++;
        if (count >= MAX_LOG_ENTRIES) {
            break;
        }
    }

    fclose(log_file);
}

int main() {
    const char *messages[] = {
        "Program started",
        "Event A occurred",
        "Event B occurred",
        "Event C occurred",
        "Program ended"
    };

    for (int i = 0; i < sizeof(messages) / sizeof(messages[0]); i++) {
        log_event(messages[i]);
    }

    print_log();

    return 0;
}