//Falcon-180B DATASET v1.0 Category: System event logger ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_LENGTH 256

typedef struct {
    char event[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

void log_event(const char* event) {
    Event e;
    strncpy(e.event, event, MAX_EVENT_LENGTH);
    e.timestamp = time(NULL);

    FILE* fp = fopen("event_log.txt", "a");
    if (fp == NULL) {
        printf("Error: could not open event log file.\n");
        exit(1);
    }

    fprintf(fp, "%s - %ld\n", e.event, e.timestamp);
    fclose(fp);
}

int main() {
    log_event("Program started");

    int choice;
    do {
        printf("\n");
        printf("1. Do something\n");
        printf("2. Do something else\n");
        printf("3. Exit\n");
        printf("\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            log_event("Doing something");
            break;
        case 2:
            log_event("Doing something else");
            break;
        case 3:
            log_event("Program ended");
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}