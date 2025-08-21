//Falcon-180B DATASET v1.0 Category: System event logger ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <errno.h>

#define MAX_EVENT_SIZE 1024
#define MAX_LOG_FILES 10
#define LOG_FILE_EXTENSION ".log"

typedef struct {
    char filename[MAX_EVENT_SIZE];
    FILE *file;
    int filesize;
} log_file_t;

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} event_t;

log_file_t log_files[MAX_LOG_FILES];
int num_log_files = 0;

void init_log_files() {
    int i;
    for (i = 0; i < MAX_LOG_FILES; i++) {
        log_files[i].file = NULL;
        log_files[i].filesize = 0;
        strcpy(log_files[i].filename, "");
    }
    num_log_files = 0;
}

int add_log_file(char *filename) {
    if (num_log_files >= MAX_LOG_FILES) {
        return -1;
    }
    strcpy(log_files[num_log_files].filename, filename);
    log_files[num_log_files].file = fopen(filename, "a");
    if (log_files[num_log_files].file == NULL) {
        return -1;
    }
    num_log_files++;
    return 0;
}

void close_log_files() {
    int i;
    for (i = 0; i < num_log_files; i++) {
        fclose(log_files[i].file);
    }
    num_log_files = 0;
}

void log_event(char *event) {
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    char timestamp[32];
    strftime(timestamp, 32, "%Y-%m-%d %H:%M:%S", tm);
    event_t log_event;
    strcpy(log_event.event, event);
    strcpy(log_event.event + strlen(log_event.event), " ");
    strcat(log_event.event, timestamp);
    int i;
    for (i = 0; i < num_log_files; i++) {
        fprintf(log_files[i].file, "%s\n", log_event.event);
    }
}

int main() {
    init_log_files();
    if (add_log_file("log1.log")!= 0) {
        printf("Error: Failed to open log file.\n");
        return 1;
    }
    if (add_log_file("log2.log")!= 0) {
        printf("Error: Failed to open log file.\n");
        return 1;
    }
    log_event("Program started.");
    sleep(1);
    log_event("Event 1.");
    sleep(2);
    log_event("Event 2.");
    close_log_files();
    return 0;
}