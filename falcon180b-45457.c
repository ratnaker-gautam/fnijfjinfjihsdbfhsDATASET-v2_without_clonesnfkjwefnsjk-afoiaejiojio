//Falcon-180B DATASET v1.0 Category: System event logger ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LINE_SIZE 1024
#define MAX_FILE_SIZE (10 * 1024 * 1024) // 10MB

typedef struct {
    char filename[256];
    FILE *file;
    size_t size;
} LogFile;

void init_log_file(LogFile *log_file, const char *filename) {
    strncpy(log_file->filename, filename, sizeof(log_file->filename));
    log_file->file = fopen(filename, "a");
    if (log_file->file == NULL) {
        fprintf(stderr, "Error opening log file '%s'\n", filename);
        exit(1);
    }
    log_file->size = 0;
}

void close_log_file(LogFile *log_file) {
    if (log_file->file!= NULL) {
        fclose(log_file->file);
        log_file->file = NULL;
    }
}

void log_event(LogFile *log_file, const char *event) {
    time_t now = time(NULL);
    char timestamp[32];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));

    size_t event_size = strlen(event);
    if (log_file->size + event_size + 2 > MAX_FILE_SIZE) {
        fprintf(stderr, "Log file reached maximum size, truncating\n");
        log_file->size = 0;
    }

    if (fwrite(timestamp, 1, strlen(timestamp), log_file->file)!= strlen(timestamp)) {
        fprintf(stderr, "Error writing to log file\n");
        exit(1);
    }

    if (fwrite(" ", 1, 1, log_file->file)!= 1) {
        fprintf(stderr, "Error writing to log file\n");
        exit(1);
    }

    if (fwrite(event, 1, event_size, log_file->file)!= event_size) {
        fprintf(stderr, "Error writing to log file\n");
        exit(1);
    }

    if (fwrite("\n", 1, 1, log_file->file)!= 1) {
        fprintf(stderr, "Error writing to log file\n");
        exit(1);
    }

    log_file->size += strlen(timestamp) + event_size + 2;
}

int main() {
    LogFile log_file;
    init_log_file(&log_file, "events.log");

    while (1) {
        char input[MAX_LINE_SIZE];
        printf("Enter an event to log: ");
        fgets(input, sizeof(input), stdin);

        char *event = strtok(input, "\n");
        log_event(&log_file, event);
    }

    close_log_file(&log_file);
    return 0;
}