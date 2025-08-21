//Falcon-180B DATASET v1.0 Category: System event logger ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LOG_SIZE 1024 * 1024 // 1 MB
#define LOG_FILE_NAME "event.log"

typedef struct {
    char event[1024];
    time_t timestamp;
} Event;

FILE *log_file = NULL;
Event events[MAX_LOG_SIZE];
int num_events = 0;

void log_event(const char *event) {
    struct timeval tv;
    gettimeofday(&tv, NULL);

    if (log_file == NULL) {
        log_file = fopen(LOG_FILE_NAME, "w+");
        if (log_file == NULL) {
            printf("Error opening log file.\n");
            exit(1);
        }
    }

    if (num_events >= MAX_LOG_SIZE) {
        printf("Log file is full.\n");
        exit(1);
    }

    strncpy(events[num_events].event, event, 1023);
    events[num_events].event[1023] = '\0';
    events[num_events].timestamp = tv.tv_sec;
    num_events++;

    fprintf(log_file, "%s\n", event);
}

void print_log() {
    if (log_file == NULL) {
        printf("No events logged.\n");
        return;
    }

    rewind(log_file);

    printf("Log:\n");
    while (fgets(events[num_events - 1].event, 1024, log_file)!= NULL) {
        printf("%s", events[num_events - 1].event);
    }
}

int main() {
    printf("Event Logger Example\n");

    log_event("Program started");

    sleep(3);

    log_event("Sleeping for 5 seconds");
    sleep(5);

    log_event("Exiting program");

    fclose(log_file);
    log_file = NULL;

    print_log();

    return 0;
}