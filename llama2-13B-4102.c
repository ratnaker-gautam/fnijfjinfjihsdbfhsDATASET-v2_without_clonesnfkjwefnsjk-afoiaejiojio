//LLAMA2-13B DATASET v1.0 Category: System event logger ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LOG_LEN 1024
#define MAX_LOG_FILES 10

struct log_entry {
    time_t timestamp;
    char message[MAX_LOG_LEN];
};

static int log_file_count = 0;
static int log_file_index = 0;
static char *log_files[MAX_LOG_FILES];

void log_message(const char *message) {
    struct log_entry entry;
    entry.timestamp = time(NULL);
    strncpy(entry.message, message, MAX_LOG_LEN);
    entry.message[MAX_LOG_LEN - 1] = '\0';

    if (log_file_count == MAX_LOG_FILES) {
        rotate_log_files();
    }

    write_log_entry(entry);
}

void rotate_log_files() {
    int i;
    for (i = 0; i < log_file_count; i++) {
        char *file_name = log_files[i];
        if (unlink(file_name) < 0) {
            perror("Failed to remove log file");
        }
    }

    log_file_count = 0;
    log_file_index = 0;

    for (i = 0; i < MAX_LOG_FILES; i++) {
        char *file_name = malloc(sizeof(char) * 20);
        sprintf(file_name, "log_%d.txt", i);
        log_files[i] = file_name;
    }
}

void write_log_entry(struct log_entry entry) {
    char file_name[20];
    sprintf(file_name, "log_%d.txt", log_file_index);
    log_file_index++;

    FILE *file = fopen(file_name, "a");
    if (!file) {
        perror("Failed to open log file");
        return;
    }

    fprintf(file, "%ld.%06ld %s\n", entry.timestamp, entry.message);
    fclose(file);
}

int main() {
    log_message("System started.");
    log_message("Received request to start service.");
    log_message("Service started successfully.");
    log_message("Received request to stop service.");
    log_message("Service stopped successfully.");

    return 0;
}