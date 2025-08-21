//Falcon-180B DATASET v1.0 Category: System event logger ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_EVENTS 1000
#define EVENT_SIZE 100

struct event {
    char message[EVENT_SIZE];
    time_t timestamp;
};

int main() {
    struct event events[MAX_EVENTS];
    int event_count = 0;
    FILE* log_file = fopen("event_log.txt", "w");

    if (log_file == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    while (1) {
        char input_buffer[EVENT_SIZE];
        printf("Enter a message to log (or type 'exit' to quit):\n");
        fgets(input_buffer, EVENT_SIZE, stdin);

        if (strcmp(input_buffer, "exit") == 0) {
            break;
        }

        strcpy(events[event_count].message, input_buffer);
        events[event_count].timestamp = time(NULL);
        event_count++;

        if (event_count >= MAX_EVENTS) {
            printf("Log is full. Please exit and restart the program.\n");
            break;
        }
    }

    fclose(log_file);
    log_file = fopen("event_log.txt", "a");

    if (log_file == NULL) {
        printf("Error reopening log file.\n");
        return 1;
    }

    for (int i = 0; i < event_count; i++) {
        fprintf(log_file, "%s - %ld\n", events[i].message, events[i].timestamp);
    }

    fclose(log_file);
    printf("Program terminated.\n");
    return 0;
}