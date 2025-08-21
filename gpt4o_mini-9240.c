//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENT_LENGTH 256
#define MAX_EVENTS 100

typedef struct {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int count;
} EventLog;

EventLog log;

void initialize_log() {
    log.count = 0;
}

void add_event(const char *message) {
    if (log.count < MAX_EVENTS) {
        strncpy(log.events[log.count].message, message, MAX_EVENT_LENGTH - 1);
        log.events[log.count].message[MAX_EVENT_LENGTH - 1] = '\0';
        log.events[log.count].timestamp = time(NULL);
        log.count++;
    } else {
        printf("Event log is full! Consider clearing the log.\n");
    }
}

void save_log() {
    FILE *file = fopen(LOG_FILE, "a");
    if (!file) {
        perror("Error opening log file");
        return;
    }

    for (int i = 0; i < log.count; i++) {
        fprintf(file, "%s - %s", ctime(&log.events[i].timestamp), log.events[i].message);
    }

    fclose(file);
    printf("Log saved to %s.\n", LOG_FILE);
}

void clear_log() {
    log.count = 0;
    printf("Event log cleared.\n");
}

void print_event_log() {
    printf("Current Event Log:\n");
    for (int i = 0; i < log.count; i++) {
        printf("[%s] %s", ctime(&log.events[i].timestamp), log.events[i].message);
    }
}

void simulate_events() {
    const char *events[] = {
        "Initialized system components.",
        "User logged in.",
        "Disk read operation successful.",
        "Network connection established.",
        "File opened: config.txt.",
        "Unrecognized command received.",
        "User logged out.",
        "Disk write operation failed.",
        "Network disconnected unexpectedly.",
        "System shutting down.",
    };

    for (int i = 0; i < 10; i++) {
        add_event(events[i]);
        sleep(1); // Simulate time passing between events
    }
}

int main() {
    initialize_log();
    simulate_events();

    printf("Do you want to save the log? (y/n): ");
    char choice;
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        save_log();
    } else {
        printf("Skipping log save.\n");
    }

    printf("Would you like to view the event log? (y/n): ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        print_event_log();
    }

    printf("Do you wish to clear the event log? (y/n): ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        clear_log();
    }

    printf("Program terminating. Good night, sweet log.\n");
    return 0;
}