//Falcon-180B DATASET v1.0 Category: System event logger ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>

#define MAX_LOG_ENTRIES 100
#define LOG_FILE_NAME "system.log"

typedef struct {
    char timestamp[20];
    char event_type[20];
    char event_message[100];
} log_entry;

log_entry log_buffer[MAX_LOG_ENTRIES];
int log_index = 0;

void log_event(char* event_type, char* event_message) {
    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    strftime(log_buffer[log_index].timestamp, 20, "%Y-%m-%d %H:%M:%S", tm);
    strcpy(log_buffer[log_index].event_type, event_type);
    strcpy(log_buffer[log_index].event_message, event_message);
    log_index++;
    if(log_index >= MAX_LOG_ENTRIES) {
        log_index = 0;
    }
}

void write_log_file() {
    FILE* log_file = fopen(LOG_FILE_NAME, "w");
    if(log_file == NULL) {
        printf("Error writing log file\n");
        return;
    }
    for(int i = 0; i < MAX_LOG_ENTRIES; i++) {
        if(log_buffer[i].timestamp[0]!= '\0') {
            fprintf(log_file, "%s %s %s\n", log_buffer[i].timestamp, log_buffer[i].event_type, log_buffer[i].event_message);
        }
    }
    fclose(log_file);
}

int main() {
    log_event("System started", "System started at");
    log_event("User logged in", "User john logged in");
    log_event("File created", "Created file test.txt");
    write_log_file();
    return 0;
}