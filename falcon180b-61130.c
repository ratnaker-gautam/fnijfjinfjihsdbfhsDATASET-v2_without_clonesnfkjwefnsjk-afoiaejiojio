//Falcon-180B DATASET v1.0 Category: System event logger ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define LOG_FILE "system_log.txt"

typedef struct {
    char message[256];
    time_t timestamp;
} LogEntry;

void write_to_log(LogEntry entry) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        printf("Failed to write to log file.\n");
        return;
    }

    fprintf(log_file, "%s - %s\n", ctime(&entry.timestamp), entry.message);
    fclose(log_file);
}

int main() {
    LogEntry log_entries[MAX_LOG_ENTRIES];
    int num_entries = 0;

    while (1) {
        printf("Enter a message to log (or type 'exit' to quit):\n");
        char message[256];
        fgets(message, sizeof(message), stdin);

        if (strcmp(message, "exit") == 0) {
            break;
        }

        if (num_entries >= MAX_LOG_ENTRIES) {
            printf("Log is full. Please delete some entries before logging more.\n");
            continue;
        }

        strcpy(log_entries[num_entries].message, message);
        log_entries[num_entries].timestamp = time(NULL);
        write_to_log(log_entries[num_entries]);
        num_entries++;
    }

    return 0;
}