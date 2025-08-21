//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define LOG_FILE "event_log.txt"

typedef struct {
    char event_type[20];
    char event_description[80];
    time_t event_time;
} log_entry;

int log_count = 0;
log_entry log_entries[MAX_LOG_ENTRIES];

void add_log_entry(char* event_type, char* event_description) {
    if (log_count >= MAX_LOG_ENTRIES) {
        printf("Error: Log is full.\n");
        return;
    }

    strcpy(log_entries[log_count].event_type, event_type);
    strcpy(log_entries[log_count].event_description, event_description);
    log_entries[log_count].event_time = time(NULL);

    log_count++;
}

void print_log() {
    if (log_count == 0) {
        printf("Log is empty.\n");
        return;
    }

    printf("Log:\n");
    for (int i = 0; i < log_count; i++) {
        printf("%s - %s\n", log_entries[i].event_type, log_entries[i].event_description);
        printf("Timestamp: %s\n", ctime(&log_entries[i].event_time));
        printf("\n");
    }
}

void save_log_to_file() {
    FILE* log_file = fopen(LOG_FILE, "w");

    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return;
    }

    for (int i = 0; i < log_count; i++) {
        fprintf(log_file, "%s - %s\n", log_entries[i].event_type, log_entries[i].event_description);
        fprintf(log_file, "Timestamp: %s\n\n", ctime(&log_entries[i].event_time));
    }

    fclose(log_file);
}

int main() {
    add_log_entry("System", "Started");
    add_log_entry("Error", "Failed to initialize");
    add_log_entry("Warning", "Low disk space");
    print_log();
    save_log_to_file();

    return 0;
}