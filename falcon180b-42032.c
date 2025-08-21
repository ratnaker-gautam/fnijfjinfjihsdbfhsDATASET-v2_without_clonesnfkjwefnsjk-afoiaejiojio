//Falcon-180B DATASET v1.0 Category: System event logger ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_ENTRIES 100
#define MAX_LOG_ENTRY_LENGTH 1024

typedef struct {
    time_t timestamp;
    char message[MAX_LOG_ENTRY_LENGTH];
} LogEntry;

void write_log_entry(FILE *log_file, const char *message) {
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);

    fprintf(log_file, "[%04d-%02d-%02d %02d:%02d:%02d] %s\n",
            tm->tm_year + 1900, tm->tm_mon + 1, tm->tm_mday,
            tm->tm_hour, tm->tm_min, tm->tm_sec, message);
}

void log_event(const char *event_name, const char *message) {
    FILE *log_file = fopen("event_log.txt", "a");

    if (log_file!= NULL) {
        write_log_entry(log_file, message);
        fclose(log_file);
    }
}

int main() {
    LogEntry log_entries[MAX_LOG_ENTRIES];
    int num_log_entries = 0;

    while (1) {
        char input_buffer[MAX_LOG_ENTRY_LENGTH];
        fgets(input_buffer, MAX_LOG_ENTRY_LENGTH, stdin);

        if (feof(stdin)) {
            break;
        }

        char *event_name = strtok(input_buffer, " ");
        char *message = strtok(NULL, "\n");

        if (event_name!= NULL && message!= NULL) {
            log_event(event_name, message);

            if (num_log_entries >= MAX_LOG_ENTRIES) {
                num_log_entries = 0;
            }

            LogEntry *entry = &log_entries[num_log_entries++];
            entry->timestamp = time(NULL);
            strncpy(entry->message, message, MAX_LOG_ENTRY_LENGTH - 1);
        }
    }

    return 0;
}