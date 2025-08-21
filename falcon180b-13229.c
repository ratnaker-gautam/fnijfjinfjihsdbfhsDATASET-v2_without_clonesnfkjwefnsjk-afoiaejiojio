//Falcon-180B DATASET v1.0 Category: System event logger ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_SIZE 1000

typedef struct {
    char event[100];
    time_t timestamp;
} log_entry;

FILE *log_file;
log_entry log[MAX_LOG_SIZE];
int log_index = 0;

void init_log() {
    log_file = fopen("event_log.txt", "w");
    if (log_file == NULL) {
        printf("Error creating log file\n");
        exit(1);
    }
}

void log_event(char *event) {
    if (log_index >= MAX_LOG_SIZE) {
        printf("Log is full\n");
        return;
    }

    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    char timestamp[20];
    strftime(timestamp, 20, "%Y-%m-%d %H:%M:%S", tm);

    strcpy(log[log_index].event, event);
    log[log_index].timestamp = now;

    fprintf(log_file, "%s: %s\n", timestamp, event);
    log_index++;
}

void print_log() {
    if (log_index == 0) {
        printf("Log is empty\n");
        return;
    }

    printf("Event log:\n");
    for (int i = 0; i < log_index; i++) {
        printf("%s: %s\n", log[i].timestamp, log[i].event);
    }
}

int main() {
    init_log();

    log_event("Program started");
    sleep(1);
    log_event("User logged in");
    sleep(2);
    log_event("File saved");
    sleep(3);
    log_event("Database query executed");

    print_log();

    fclose(log_file);
    return 0;
}