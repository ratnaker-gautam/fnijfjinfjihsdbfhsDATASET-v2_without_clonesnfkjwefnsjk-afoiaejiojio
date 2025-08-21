//Falcon-180B DATASET v1.0 Category: System event logger ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

#define MAX_LOG_FILE_SIZE 1000000 // 1 MB
#define LOG_FILE_NAME "log.txt"

typedef struct {
    char event_type[20];
    char event_description[100];
    char event_datetime[20];
} event_log;

FILE *log_file;

void init_log_file() {
    log_file = fopen(LOG_FILE_NAME, "a");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }
}

void close_log_file() {
    fclose(log_file);
}

void write_event_log(event_log event) {
    fprintf(log_file, "%s | %s | %s\n", event.event_type, event.event_description, event.event_datetime);
}

void log_event(char *event_type, char *event_description) {
    event_log event;
    strcpy(event.event_type, event_type);
    strcpy(event.event_description, event_description);
    time_t raw_time;
    struct tm *time_info;
    time(&raw_time);
    time_info = localtime(&raw_time);
    strftime(event.event_datetime, 20, "%Y-%m-%d %H:%M:%S", time_info);
    write_event_log(event);
}

int main() {
    init_log_file();
    int i = 0;
    while (1) {
        log_event("Info", "Program is running.");
        i++;
        if (i == 10) {
            log_event("Warning", "Reached 10 iterations. Exiting program.");
            break;
        }
        sleep(1);
    }
    close_log_file();
    return 0;
}