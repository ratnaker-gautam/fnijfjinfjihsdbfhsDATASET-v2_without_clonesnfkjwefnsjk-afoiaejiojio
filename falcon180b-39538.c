//Falcon-180B DATASET v1.0 Category: System event logger ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILE "system_log.txt"
#define MAX_LOG_ENTRIES 1000
#define LOG_ENTRY_SIZE 1024

typedef struct {
    char timestamp[26];
    char event[LOG_ENTRY_SIZE - 26];
} log_entry;

FILE *log_file;
log_entry log_entries[MAX_LOG_ENTRIES];
int num_entries = 0;

void init_log() {
    log_file = fopen(LOG_FILE, "w");
    if (log_file == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }
    fprintf(log_file, "Timestamp\tEvent\n");
    fclose(log_file);
    log_file = fopen(LOG_FILE, "a");
}

void log_event(char *event) {
    time_t now = time(NULL);
    strftime(log_entries[num_entries].timestamp, 26, "%Y-%m-%d %H:%M:%S", localtime(&now));
    strncpy(log_entries[num_entries].event, event, LOG_ENTRY_SIZE - 26);
    fprintf(log_file, "%s\t%s\n", log_entries[num_entries].timestamp, log_entries[num_entries].event);
    num_entries++;
    if (num_entries >= MAX_LOG_ENTRIES) {
        fclose(log_file);
        log_file = fopen(LOG_FILE, "w");
        fprintf(log_file, "Timestamp\tEvent\n");
        fclose(log_file);
        log_file = fopen(LOG_FILE, "a");
    }
}

int main() {
    init_log();

    log_event("System started");

    sleep(1);

    log_event("User logged in");

    sleep(2);

    log_event("File opened");

    sleep(3);

    log_event("File saved");

    sleep(4);

    log_event("System shutdown");

    fclose(log_file);
    return 0;
}