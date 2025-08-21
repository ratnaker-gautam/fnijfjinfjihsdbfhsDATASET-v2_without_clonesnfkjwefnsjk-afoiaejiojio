//Falcon-180B DATASET v1.0 Category: System event logger ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LOG_FILE "system_event_log.txt"
#define MAX_LOG_ENTRIES 100

typedef struct {
    char event_type[20];
    char event_message[100];
    time_t event_time;
} LogEntry;

FILE *log_file;
int num_entries = 0;

void initialize_log() {
    log_file = fopen(LOG_FILE, "w");
    if (log_file == NULL) {
        printf("Error: could not create log file.\n");
        exit(1);
    }
    printf("System event logger initialized.\n");
}

void log_event(char *event_type, char *event_message) {
    if (num_entries >= MAX_LOG_ENTRIES) {
        printf("Error: log file is full.\n");
        return;
    }

    struct tm tm;
    time(&tm);
    char timestamp[30];
    strftime(timestamp, 30, "%Y-%m-%d %H:%M:%S", &tm);

    LogEntry entry = {
       .event_type = event_type,
       .event_message = event_message,
       .event_time = tm.tm_sec
    };

    fprintf(log_file, "%s - %s\n", timestamp, entry.event_message);
    fflush(log_file);
    num_entries++;
}

void close_log() {
    fclose(log_file);
    printf("System event logger closed.\n");
}

int main() {
    initialize_log();

    log_event("INFO", "System event logger started.");

    sleep(2);

    log_event("WARNING", "CPU usage is high.");

    sleep(2);

    log_event("ERROR", "Memory allocation failed.");

    close_log();

    return 0;
}