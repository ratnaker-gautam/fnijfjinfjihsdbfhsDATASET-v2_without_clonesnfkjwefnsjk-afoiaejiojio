//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define EVENT_DESC_LENGTH 256

typedef struct {
    char description[EVENT_DESC_LENGTH];
    time_t timestamp;
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int event_count;
} EventLogger;

void initialize_logger(EventLogger *logger) {
    logger->event_count = 0;
}

void log_event(EventLogger *logger, const char *description) {
    if (logger->event_count < MAX_EVENTS) {
        strncpy(logger->events[logger->event_count].description, description, EVENT_DESC_LENGTH);
        logger->events[logger->event_count].timestamp = time(NULL);
        logger->event_count++;
    } else {
        printf("Alas! The event log is full and cannot hold more tales of yore!\n");
    }
}

void print_log(const EventLogger *logger) {
    printf("\n----- The Chronicles of Events -----\n");
    for (int i = 0; i < logger->event_count; i++) {
        char time_str[26];
        struct tm *tm_info;

        tm_info = localtime(&logger->events[i].timestamp);
        strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm_info);

        printf("Event %d: [%s] - %s\n", i + 1, time_str, logger->events[i].description);
    }
    printf("-----------------------------------\n");
}

void save_log_to_file(const EventLogger *logger) {
    FILE *file = fopen("event_log.txt", "w");
    if (!file) {
        printf("Alas! The scribe could not write the chronicles to parchment!\n");
        return;
    }
    
    fprintf(file, "----- The Chronicles of Events -----\n");
    for (int i = 0; i < logger->event_count; i++) {
        char time_str[26];
        struct tm *tm_info;

        tm_info = localtime(&logger->events[i].timestamp);
        strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm_info);

        fprintf(file, "Event %d: [%s] - %s\n", i + 1, time_str, logger->events[i].description);
    }
    fprintf(file, "-----------------------------------\n");
    fclose(file);
    printf("The chronicles have been successfully penned to parchment!\n");
}

void clear_log(EventLogger *logger) {
    logger->event_count = 0;
    printf("The chronicles have been cleared from this tome!\n");
}

int main() {
    EventLogger logger;
    initialize_logger(&logger);
    
    char command[EVENT_DESC_LENGTH];

    while (1) {
        printf("\nEnter a command (log, view, save, clear, exit): ");
        fgets(command, EVENT_DESC_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline

        if (strcmp(command, "log") == 0) {
            char event_desc[EVENT_DESC_LENGTH];
            printf("What tale would you like to log? ");
            fgets(event_desc, EVENT_DESC_LENGTH, stdin);
            event_desc[strcspn(event_desc, "\n")] = 0; // Remove trailing newline
            log_event(&logger, event_desc);

        } else if (strcmp(command, "view") == 0) {
            print_log(&logger);

        } else if (strcmp(command, "save") == 0) {
            save_log_to_file(&logger);

        } else if (strcmp(command, "clear") == 0) {
            clear_log(&logger);

        } else if (strcmp(command, "exit") == 0) {
            printf("Farewell, noble traveler! May your journeys be fruitful!\n");
            break;

        } else {
            printf("Alas! That command is beyond my ken. Please try again!\n");
        }
    }

    return 0;
}