//Falcon-180B DATASET v1.0 Category: System event logger ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/timeb.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_EVENT_SIZE 1024
#define EVENT_FILE_MODE (S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH)

#define EVENT_TYPE_INFO 0
#define EVENT_TYPE_WARNING 1
#define EVENT_TYPE_ERROR 2
#define EVENT_TYPE_CRITICAL 3

typedef struct {
    char message[MAX_EVENT_SIZE];
    int type;
    time_t timestamp;
} Event;

void log_event(int type, const char* message) {
    Event event = {0};
    strncpy(event.message, message, MAX_EVENT_SIZE - 1);
    event.message[MAX_EVENT_SIZE - 1] = '\0';
    event.type = type;
    event.timestamp = time(NULL);

    FILE* event_file = fopen("event_log.txt", "a");
    if (event_file == NULL) {
        fprintf(stderr, "Failed to open event log file.\n");
        exit(1);
    }

    fprintf(event_file, "[%d] %s\n", event.timestamp, event.message);
    fclose(event_file);
}

int main() {
    log_event(EVENT_TYPE_INFO, "Program started.");

    // Do some work...

    log_event(EVENT_TYPE_WARNING, "Something went wrong.");

    // Do some more work...

    log_event(EVENT_TYPE_ERROR, "An error occurred.");

    // Do even more work...

    log_event(EVENT_TYPE_CRITICAL, "A critical error occurred.");

    return 0;
}