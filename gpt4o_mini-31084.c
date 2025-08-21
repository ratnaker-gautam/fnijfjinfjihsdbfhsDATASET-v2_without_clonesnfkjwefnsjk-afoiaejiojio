//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENTS 100

typedef struct {
    time_t timestamp;
    char event[256];
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int count;
} EventLogger;

void init_logger(EventLogger *logger) {
    logger->count = 0;
}

void log_event(EventLogger *logger, const char *event_description) {
    if (logger->count < MAX_EVENTS) {
        time(&logger->events[logger->count].timestamp);
        strncpy(logger->events[logger->count].event, event_description, sizeof(logger->events[logger->count].event) - 1);
        logger->events[logger->count].event[sizeof(logger->events[logger->count].event) - 1] = '\0'; // null-terminate
        logger->count++;
    } else {
        printf("Event log is full. Please clear the log before adding new events.\n");
    }
}

void save_log_to_file(EventLogger *logger) {
    FILE *file = fopen(LOG_FILE, "a");
    if (!file) {
        perror("Unable to open log file");
        return;
    }

    for (int i = 0; i < logger->count; i++) {
        char buffer[30];
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localtime(&logger->events[i].timestamp));
        fprintf(file, "[%s] %s\n", buffer, logger->events[i].event);
    }

    fclose(file);
}

void clear_log(EventLogger *logger) {
    logger->count = 0;
    remove(LOG_FILE); // Delete the log file
    printf("Event log cleared.\n");
}

void view_log(EventLogger *logger) {
    FILE *file = fopen(LOG_FILE, "r");
    if (!file) {
        perror("Unable to open log file");
        return;
    }

    char line[512];
    printf("Event Log:\n");
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }

    fclose(file);
}

void print_menu() {
    printf("\nEvent Logger Menu:\n");
    printf("1. Log an event\n");
    printf("2. View event log\n");
    printf("3. Clear event log\n");
    printf("4. Exit\n");
    printf("Choose an option: ");
}

int main() {
    EventLogger logger;
    init_logger(&logger);

    int choice;
    char event_description[256];

    do {
        print_menu();
        scanf("%d", &choice);
        getchar(); // Consume newline character after the number

        switch (choice) {
            case 1:
                printf("Enter event description: ");
                fgets(event_description, sizeof(event_description), stdin);
                event_description[strcspn(event_description, "\n")] = 0;  // Remove newline
                log_event(&logger, event_description);
                save_log_to_file(&logger);
                printf("Event logged successfully.\n");
                break;

            case 2:
                view_log(&logger);
                break;

            case 3:
                clear_log(&logger);
                break;

            case 4:
                printf("Exiting the event logger. Goodbye!\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 4);

    return 0;
}