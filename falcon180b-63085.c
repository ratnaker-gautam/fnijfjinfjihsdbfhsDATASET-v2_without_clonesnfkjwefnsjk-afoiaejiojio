//Falcon-180B DATASET v1.0 Category: System event logger ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>

#define EVENT_LOG_FILE "event_log.txt"
#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_SIZE 1024

typedef struct {
    char event_type[32];
    char event_data[MAX_LOG_ENTRY_SIZE - 32];
    time_t timestamp;
} EventLogEntry;

int main() {
    FILE* event_log_file = NULL;
    EventLogEntry event_log_entries[MAX_LOG_ENTRIES];
    int num_entries = 0;

    event_log_file = fopen(EVENT_LOG_FILE, "a+");
    if (event_log_file == NULL) {
        printf("Error opening event log file.\n");
        return 1;
    }

    // Read existing entries from the event log file
    rewind(event_log_file);
    while (fgets(event_log_entries[num_entries].event_type, 32, event_log_file)!= NULL) {
        fgets(event_log_entries[num_entries].event_data, MAX_LOG_ENTRY_SIZE - 32, event_log_file);
        event_log_entries[num_entries].timestamp = time(NULL);
        num_entries++;
    }

    // Write new entries to the event log file
    while (1) {
        printf("Enter event type (max 32 characters): ");
        fgets(event_log_entries[num_entries].event_type, 32, stdin);
        printf("Enter event data (max %d characters): ", MAX_LOG_ENTRY_SIZE - 32);
        fgets(event_log_entries[num_entries].event_data, MAX_LOG_ENTRY_SIZE - 32, stdin);
        event_log_entries[num_entries].timestamp = time(NULL);
        num_entries++;

        if (num_entries >= MAX_LOG_ENTRIES) {
            printf("Event log is full. Exiting program.\n");
            break;
        }

        fseek(event_log_file, 0, SEEK_END);
        fprintf(event_log_file, "%s %s %ld\n", event_log_entries[num_entries - 1].event_type, event_log_entries[num_entries - 1].event_data, event_log_entries[num_entries - 1].timestamp);
        fflush(event_log_file);
    }

    fclose(event_log_file);
    return 0;
}