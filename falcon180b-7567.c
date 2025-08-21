//Falcon-180B DATASET v1.0 Category: System event logger ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LOG_SIZE 1000000 // 1 MB
#define MAX_LOG_ENTRIES 10000
#define LOG_FILE "system_event_log.txt"

typedef struct {
    time_t timestamp;
    char event[100];
} log_entry;

FILE *log_file;
log_entry log_buffer[MAX_LOG_ENTRIES];
int log_index = 0;

void init_log() {
    log_file = fopen(LOG_FILE, "a+");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }
    setvbuf(log_file, NULL, _IONBF, 0); // Disable buffering for real-time logging
    for (int i = 0; i < MAX_LOG_ENTRIES; i++) {
        log_buffer[i].timestamp = 0;
        strcpy(log_buffer[i].event, "");
    }
}

void log_event(char *event) {
    if (log_index >= MAX_LOG_ENTRIES) {
        printf("Warning: Log buffer full. Discarding event.\n");
        return;
    }
    log_buffer[log_index].timestamp = time(NULL);
    strcpy(log_buffer[log_index].event, event);
    log_index++;
    fprintf(log_file, "%s\n", event);
    fflush(log_file);
}

void close_log() {
    fclose(log_file);
}

int main() {
    init_log();

    while (1) {
        log_event("System event occurred.");
        sleep(1);
    }

    close_log();
    return 0;
}