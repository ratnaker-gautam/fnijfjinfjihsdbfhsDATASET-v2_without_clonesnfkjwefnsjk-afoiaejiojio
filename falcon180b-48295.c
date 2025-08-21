//Falcon-180B DATASET v1.0 Category: System event logger ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>

#define MAX_EVENTS 5000
#define MAX_EVENT_LENGTH 100
#define EVENT_FILE "event_log.txt"

struct event {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
};

FILE *event_file;
int event_count = 0;

void log_event(char *message) {
    if (event_count >= MAX_EVENTS) {
        fprintf(stderr, "Event log is full. Event not logged.\n");
        return;
    }

    struct event new_event;
    strncpy(new_event.message, message, MAX_EVENT_LENGTH);
    new_event.timestamp = time(NULL);

    if (event_file == NULL) {
        event_file = fopen(EVENT_FILE, "w");
        if (event_file == NULL) {
            fprintf(stderr, "Unable to open event log file.\n");
            return;
        }
    }

    fseek(event_file, 0, SEEK_END);
    fprintf(event_file, "%s\n", new_event.message);
    fclose(event_file);

    event_count++;
}

int main() {
    srand(time(NULL));

    event_file = fopen(EVENT_FILE, "a");
    if (event_file == NULL) {
        fprintf(stderr, "Unable to open event log file.\n");
        return 1;
    }

    int choice;
    do {
        printf("Enter your choice:\n");
        printf("1. Log an event\n");
        printf("2. View event log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char message[MAX_EVENT_LENGTH];
                printf("Enter your message (max %d characters):\n", MAX_EVENT_LENGTH);
                scanf("%[^\n]", message);
                log_event(message);
                break;
            case 2:
                rewind(event_file);
                printf("Event log:\n");
                while (fgets(message, MAX_EVENT_LENGTH, event_file)!= NULL) {
                    printf("%s", message);
                }
                break;
            case 3:
                fclose(event_file);
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}