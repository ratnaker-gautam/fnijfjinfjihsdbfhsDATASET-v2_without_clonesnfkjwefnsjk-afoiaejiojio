//Falcon-180B DATASET v1.0 Category: System event logger ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1000
#define LOG_FILE "event_log.txt"

typedef struct {
    char event_type[50];
    char event_description[200];
    time_t event_time;
} Event;

FILE *log_file = NULL;
int log_count = 0;

void log_event(Event event) {
    if (log_file == NULL) {
        log_file = fopen(LOG_FILE, "w+");
        if (log_file == NULL) {
            printf("Error: Failed to open log file!\n");
            exit(1);
        }
    }

    fprintf(log_file, "Event Type: %s\n", event.event_type);
    fprintf(log_file, "Event Description: %s\n", event.event_description);
    fprintf(log_file, "Event Time: %s\n\n", ctime(&event.event_time));

    log_count++;
    if (log_count >= MAX_LOG_SIZE) {
        fclose(log_file);
        log_file = NULL;
        printf("Log file reached maximum size, logging stopped!\n");
    }
}

int main() {
    log_file = fopen(LOG_FILE, "a+");
    if (log_file == NULL) {
        printf("Error: Failed to open log file!\n");
        exit(1);
    }

    Event event1 = {"System Startup", "The system has started up", time(NULL)};
    Event event2 = {"User Login", "User JohnDoe logged in", time(NULL)};
    Event event3 = {"File Deletion", "File test.txt was deleted", time(NULL)};

    log_event(event1);
    log_event(event2);
    log_event(event3);

    fclose(log_file);
    return 0;
}