//Falcon-180B DATASET v1.0 Category: System event logger ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define MAX_LOG_ENTRIES 100
#define LOG_FILE "event_log.txt"

typedef struct {
    char event_type[20];
    char event_description[100];
    time_t event_time;
} EventLogEntry;

EventLogEntry log_entries[MAX_LOG_ENTRIES];
int log_entries_count = 0;

void add_log_entry(char* event_type, char* event_description) {
    if (log_entries_count >= MAX_LOG_ENTRIES) {
        fprintf(stderr, "Error: Log is full.\n");
        return;
    }

    strncpy(log_entries[log_entries_count].event_type, event_type, 20);
    strncpy(log_entries[log_entries_count].event_description, event_description, 100);
    log_entries[log_entries_count].event_time = time(NULL);

    log_entries_count++;

    FILE* log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        fprintf(stderr, "Error: Could not open log file for writing.\n");
        return;
    }

    fprintf(log_file, "%s - %s\n", log_entries[log_entries_count - 1].event_type, log_entries[log_entries_count - 1].event_description);

    fclose(log_file);
}

void print_log() {
    FILE* log_file = fopen(LOG_FILE, "r");
    if (log_file == NULL) {
        fprintf(stderr, "Error: Could not open log file for reading.\n");
        return;
    }

    char line[200];
    while (fgets(line, 200, log_file)!= NULL) {
        printf("%s", line);
    }

    fclose(log_file);
}

int main() {
    add_log_entry("Startup", "Program started successfully");

    printf("Program started.\n");

    add_log_entry("Info", "Program running smoothly");

    printf("Program running.\n");

    add_log_entry("Warning", "Memory usage high");

    printf("Memory usage high.\n");

    add_log_entry("Error", "Could not open file");

    printf("Error occurred.\n");

    print_log();

    return 0;
}