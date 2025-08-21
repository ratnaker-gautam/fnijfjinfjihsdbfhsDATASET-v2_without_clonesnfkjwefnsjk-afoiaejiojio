//Falcon-180B DATASET v1.0 Category: System event logger ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1000
#define LOG_FILE "system_log.txt"

typedef struct {
    time_t timestamp;
    char message[100];
} log_entry_t;

FILE *log_file = NULL;
log_entry_t log_buffer[MAX_LOG_SIZE];
int log_buffer_index = 0;

void initialize_log() {
    log_file = fopen(LOG_FILE, "w");
    if (log_file == NULL) {
        printf("Error: could not open log file\n");
        exit(1);
    }
    memset(log_buffer, 0, sizeof(log_buffer));
}

void log_event(char *message) {
    if (log_buffer_index >= MAX_LOG_SIZE) {
        printf("Error: log buffer is full\n");
        return;
    }
    strncpy(log_buffer[log_buffer_index].message, message, 99);
    log_buffer[log_buffer_index].timestamp = time(NULL);
    log_buffer_index++;
}

void write_to_log() {
    if (log_buffer_index == 0) {
        return;
    }
    fseek(log_file, 0, SEEK_SET);
    for (int i = 0; i < log_buffer_index; i++) {
        fprintf(log_file, "%s %s\n", ctime(&log_buffer[i].timestamp), log_buffer[i].message);
    }
    fclose(log_file);
    log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        printf("Error: could not open log file\n");
        exit(1);
    }
}

int main() {
    initialize_log();

    log_event("System started");
    log_event("User logged in");
    log_event("File opened");
    log_event("File closed");

    write_to_log();

    return 0;
}