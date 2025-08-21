//Falcon-180B DATASET v1.0 Category: System event logger ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define LOG_FILE "event_log.txt"

typedef struct {
    char event_type[50];
    char event_description[200];
    time_t event_time;
} log_entry_t;

FILE *log_file = NULL;
log_entry_t log_entries[MAX_LOG_ENTRIES];
int num_log_entries = 0;

void init_log() {
    log_file = fopen(LOG_FILE, "w");
    if (log_file == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }
}

void log_event(char *event_type, char *event_description) {
    if (num_log_entries >= MAX_LOG_ENTRIES) {
        printf("Error: log is full.\n");
        return;
    }

    log_entry_t new_entry;
    strcpy(new_entry.event_type, event_type);
    strcpy(new_entry.event_description, event_description);
    new_entry.event_time = time(NULL);

    fseek(log_file, 0, SEEK_END);
    fwrite(&new_entry, sizeof(log_entry_t), 1, log_file);
    fclose(log_file);
    log_file = fopen(LOG_FILE, "a");

    num_log_entries++;
}

void print_log() {
    if (num_log_entries == 0) {
        printf("Log is empty.\n");
        return;
    }

    rewind(log_file);
    printf("Event log:\n");
    printf("--------------------\n");

    for (int i = 0; i < num_log_entries; i++) {
        fread(&log_entries[i], sizeof(log_entry_t), 1, log_file);
        printf("%s - %s\n", log_entries[i].event_type, log_entries[i].event_description);
        printf("Timestamp: %s\n", ctime(&log_entries[i].event_time));
        printf("--------------------\n");
    }

    fclose(log_file);
}

int main() {
    init_log();

    log_event("System start", "Program started");
    sleep(1);
    log_event("User login", "John Doe logged in");
    sleep(2);
    log_event("File created", "Created file.txt");

    print_log();

    return 0;
}