//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_SIZE 1000
#define MAX_LOG_ENTRIES 100
#define LOG_FILE_NAME "log.txt"

typedef struct {
    char message[2048];
    time_t timestamp;
} log_entry;

log_entry log[MAX_LOG_ENTRIES];
int log_count = 0;

void write_to_file() {
    FILE *log_file;
    int i;

    log_file = fopen(LOG_FILE_NAME, "w+");
    if (log_file == NULL) {
        printf("Error opening log file\n");
        exit(1);
    }

    for (i = 0; i < log_count; i++) {
        fprintf(log_file, "%s\n", log[i].message);
    }

    fclose(log_file);
}

void add_log_entry(char *message) {
    if (log_count >= MAX_LOG_ENTRIES) {
        write_to_file();
    }

    strncpy(log[log_count].message, message, 2048);
    log[log_count].timestamp = time(NULL);
    log_count++;
}

void main() {
    int i;

    printf("Starting log program\n");

    for (i = 0; i < LOG_SIZE; i++) {
        if (i % 10 == 0) {
            add_log_entry("Log entry at line ");
        } else {
            add_log_entry("This is a test log message ");
        }
    }

    write_to_file();

    printf("Log program finished\n");
}