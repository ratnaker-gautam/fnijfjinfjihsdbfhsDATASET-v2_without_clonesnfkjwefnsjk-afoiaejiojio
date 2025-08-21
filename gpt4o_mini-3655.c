//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_MESSAGE_LENGTH 256

typedef struct Event {
    time_t timestamp;
    char message[EVENT_MESSAGE_LENGTH];
} Event;

typedef struct Logger {
    Event events[MAX_EVENTS];
    int event_count;
} Logger;

// Function prototypes
void initialize_logger(Logger* logger);
void log_event(Logger* logger, const char* message);
void display_events(Logger* logger);
void save_events_to_file(Logger* logger, const char* filename);
void load_events_from_file(Logger* logger, const char* filename);

void initialize_logger(Logger* logger) {
    logger->event_count = 0;
}

void log_event(Logger* logger, const char* message) {
    if (logger->event_count >= MAX_EVENTS) {
        printf("Event log is full! Cannot log the new event.\n");
        return;
    }
  
    Event* new_event = &logger->events[logger->event_count++];
    new_event->timestamp = time(NULL);
    strncpy(new_event->message, message, EVENT_MESSAGE_LENGTH - 1);
    new_event->message[EVENT_MESSAGE_LENGTH - 1] = '\0'; // Ensure null-termination
    printf("Event logged: %s\n", message);
}

void display_events(Logger* logger) {
    if (logger->event_count == 0) {
        printf("No events logged.\n");
        return;
    }
    
    printf("Recent events:\n");
    for (int i = 0; i < logger->event_count; i++) {
        char time_str[26];
        ctime_r(&logger->events[i].timestamp, time_str);
        time_str[strlen(time_str) - 1] = '\0'; // Remove newline character

        printf("[%s] %s\n", time_str, logger->events[i].message);
    }
}

void save_events_to_file(Logger* logger, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        perror("Failed to open file");
        return;
    }
    
    for (int i = 0; i < logger->event_count; i++) {
        char time_str[26];
        ctime_r(&logger->events[i].timestamp, time_str);
        time_str[strlen(time_str) - 1] = '\0'; // Remove newline character
        fprintf(file, "[%s] %s\n", time_str, logger->events[i].message);
    }
    
    fclose(file);
    printf("Events saved to %s\n", filename);
}

void load_events_from_file(Logger* logger, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    initialize_logger(logger); // Reset the logger
    char line[EVENT_MESSAGE_LENGTH + 26]; // 26 for timestamp, 1 for newline
    while (fgets(line, sizeof(line), file) && logger->event_count < MAX_EVENTS) {
        sscanf(line, "[%*[0-9 -:]] %255[^\n]", logger->events[logger->event_count].message);
        logger->events[logger->event_count].timestamp = time(NULL); // Set current time
        logger->event_count++;
    }

    fclose(file);
    printf("Events loaded from %s\n", filename);
}

int main() {
    Logger logger;
    initialize_logger(&logger);
    
    int choice;
    char event_message[EVENT_MESSAGE_LENGTH];
    const char* filename = "event_log.txt";

    do {
        printf("\nSherlock's Event Logger\n");
        printf("1. Log a new event\n");
        printf("2. Display events\n");
        printf("3. Save events to file\n");
        printf("4. Load events from file\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // to consume the newline character

        switch (choice) {
            case 1:
                printf("Enter event message: ");
                fgets(event_message, sizeof(event_message), stdin);
                event_message[strcspn(event_message, "\n")] = 0; // Remove newline
                log_event(&logger, event_message);
                break;
                
            case 2:
                display_events(&logger);
                break;
                
            case 3:
                save_events_to_file(&logger, filename);
                break;

            case 4:
                load_events_from_file(&logger, filename);
                break;

            case 0:
                printf("Exiting Sherlock's Event Logger. Goodbye!\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 0);

    return 0;
}