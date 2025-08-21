//Falcon-180B DATASET v1.0 Category: System event logger ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_BUF_SIZE 256

typedef struct {
    char type[EVENT_BUF_SIZE];
    char message[EVENT_BUF_SIZE];
    time_t timestamp;
} Event;

void log_event(const char* type, const char* message) {
    Event event;
    strncpy(event.type, type, EVENT_BUF_SIZE);
    strncpy(event.message, message, EVENT_BUF_SIZE);
    event.timestamp = time(NULL);

    FILE* log_file = fopen("event_log.txt", "a");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    fprintf(log_file, "%s - %s\n", event.type, event.message);
    fclose(log_file);
}

void print_log(FILE* log_file) {
    rewind(log_file);

    char line[EVENT_BUF_SIZE];
    while (fgets(line, EVENT_BUF_SIZE, log_file)!= NULL) {
        printf("%s", line);
    }
}

int main() {
    srand(time(NULL));

    Event events[MAX_EVENTS];
    int event_count = 0;

    while (event_count < MAX_EVENTS) {
        int event_type = rand() % 4;
        switch (event_type) {
            case 0:
                log_event("INFO", "Program started.");
                break;
            case 1:
                log_event("ERROR", "An error occurred.");
                break;
            case 2:
                log_event("WARNING", "A warning was issued.");
                break;
            case 3:
                log_event("DEBUG", "Debug information was recorded.");
                break;
        }

        event_count++;
    }

    FILE* log_file = fopen("event_log.txt", "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    print_log(log_file);

    fclose(log_file);

    return 0;
}