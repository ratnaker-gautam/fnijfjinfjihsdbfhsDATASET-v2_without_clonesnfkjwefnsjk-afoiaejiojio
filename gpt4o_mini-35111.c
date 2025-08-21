//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENTS 100
#define EVENT_LENGTH 256

typedef struct {
    time_t timestamp;
    char event[EVENT_LENGTH];
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int event_count;
} EventLogger;

void log_event(EventLogger *logger, const char *event_message) {
    if (logger->event_count < MAX_EVENTS) {
        logger->events[logger->event_count].timestamp = time(NULL);
        strncpy(logger->events[logger->event_count].event, event_message, EVENT_LENGTH - 1);
        logger->events[logger->event_count].event[EVENT_LENGTH - 1] = '\0'; // Null-terminate
        logger->event_count++;
    } else {
        printf("Log full! Cannot log more events.\n");
    }
}

void write_log_to_file(EventLogger *logger) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file) {
        for (int i = 0; i < logger->event_count; i++) {
            fprintf(file, "[%s] %s\n", ctime(&logger->events[i].timestamp), logger->events[i].event);
        }
        fclose(file);
        logger->event_count = 0; // Clear logged events after writing to file
    } else {
        printf("Could not open log file for writing.\n");
    }
}

void initialize_logger(EventLogger *logger) {
    logger->event_count = 0;
    printf("Event logger initialized amidst the wreckage of civilization.\n");
}

void simulate_post_apocalyptic_events(EventLogger *logger) {
    const char *events[] = {
        "Scavenger found a can of beans.",
        "Raiders attacked the settlement.",
        "An eerie silence fell upon the wasteland.",
        "Found an old radio broadcasting static.",
        "A stray dog joined the ragtag group.",
        "Weather conditions worsened; storm incoming!",
        "A new shelter was erected from rubble.",
        "Resources depleted; rationing begins.",
        "A generator was salvaged and repaired.",
        "A lone wanderer approached the encampment."
    };

    for (int i = 0; i < 10; i++) {
        const char *event = events[rand() % 10];
        log_event(logger, event);
        sleep(1); // Simulate time passage
    }
}

void display_log(EventLogger *logger) {
    printf("Current Events Log:\n");
    for (int i = 0; i < logger->event_count; i++) {
        printf("[%s] %s\n", ctime(&logger->events[i].timestamp), logger->events[i].event);
    }
}

int main() {
    srand(time(NULL));

    EventLogger logger;
    initialize_logger(&logger);

    printf("A post-apocalyptic world awaits...\n");
    
    simulate_post_apocalyptic_events(&logger);
    
    display_log(&logger);

    write_log_to_file(&logger);

    printf("Events logged successfully into '%s'.\n", LOG_FILE);
    printf("The sun sets over a frail humanity...\n");

    return 0;
}