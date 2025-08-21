//Falcon-180B DATASET v1.0 Category: System event logger ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define EVENT_LOG_FILE "event_log.txt"

typedef struct {
    time_t timestamp;
    char* event;
} EventLogEntry;

void log_event(const char* event) {
    time_t now = time(NULL);
    EventLogEntry entry = {now, strdup(event)};

    FILE* log_file = fopen(EVENT_LOG_FILE, "a");
    if (log_file == NULL) {
        printf("Error: could not open event log file.\n");
        exit(1);
    }

    fprintf(log_file, "%s\n", ctime(&now));
    fprintf(log_file, "Event: %s\n", entry.event);
    fclose(log_file);
}

int main() {
    log_event("Program started");

    int choice;
    while (1) {
        printf("Enter 1 to log an event\n");
        printf("Enter 2 to view the event log\n");
        printf("Enter 3 to exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char event[100];
                printf("Enter the event to log: ");
                scanf("%s", event);
                log_event(event);
                break;
            case 2:
                system("cat event_log.txt");
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}