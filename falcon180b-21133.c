//Falcon-180B DATASET v1.0 Category: System event logger ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define EVENT_LOG_FILE "event.log"
#define MAX_LOG_ENTRIES 1000
#define MAX_EVENT_LENGTH 512

typedef struct {
    char event[MAX_EVENT_LENGTH];
    time_t timestamp;
} log_entry_t;

FILE *log_file = NULL;
log_entry_t log_entries[MAX_LOG_ENTRIES] = { { "", 0 } };
int num_entries = 0;

void init_event_logger() {
    log_file = fopen(EVENT_LOG_FILE, "a");
    if (log_file == NULL) {
        printf("Error opening event log file\n");
        exit(1);
    }
}

void log_event(char *event) {
    time_t now = time(NULL);
    if (num_entries >= MAX_LOG_ENTRIES) {
        log_entries[0].timestamp = now;
        strcpy(log_entries[0].event, event);
        fseek(log_file, 0, SEEK_SET);
        ftruncate(fileno(log_file), 0);
        fwrite(log_entries, sizeof(log_entry_t), 1, log_file);
        num_entries = 1;
    } else {
        log_entries[num_entries].timestamp = now;
        strcpy(log_entries[num_entries].event, event);
        num_entries++;
    }
}

void close_event_logger() {
    fclose(log_file);
}

void print_event_log() {
    if (log_file == NULL) {
        printf("Event log file not initialized\n");
        return;
    }

    rewind(log_file);
    while (fread(log_entries, sizeof(log_entry_t), 1, log_file) == 1) {
        printf("%s (%ld)\n", log_entries->event, log_entries->timestamp);
    }
}

int main() {
    init_event_logger();

    log_event("Program started");
    sleep(1);
    log_event("Initialization complete");
    sleep(2);
    log_event("Processing data");
    sleep(3);
    log_event("Data processing complete");

    close_event_logger();

    print_event_log();

    return 0;
}