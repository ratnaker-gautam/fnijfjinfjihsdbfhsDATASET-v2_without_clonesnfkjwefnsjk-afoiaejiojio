//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 256

// A structure to hold the event details
typedef struct {
    time_t timestamp;
    char event_message[EVENT_SIZE];
} Event;

// An array to hold the events and an index to keep track of the next position
static Event event_log[MAX_EVENTS];
static int log_index = 0;

// Function to log an event
void log_event(const char *message) {
    if (log_index < MAX_EVENTS) {
        time(&event_log[log_index].timestamp); // Capture the current time
        strncpy(event_log[log_index].event_message, message, EVENT_SIZE);
        log_index++;
    } else {
        printf("Event log is full! Event discarded: %s\n", message);
    }
}

// Function to display all logged events
void display_events() {
    printf("Event Log:\n");
    for (int i = 0; i < log_index; i++) {
        char buffer[26];
        ctime_r(&event_log[i].timestamp, buffer); // Convert the time to a readable format
        buffer[strlen(buffer) - 1] = '\0'; // Remove the newline added by ctime_r
        printf("[%s] : %s\n", buffer, event_log[i].event_message);
    }
}

// Sherlock Holmes-inspired functions
void observe_scene(const char *scene_detail) {
    char message[EVENT_SIZE];
    snprintf(message, EVENT_SIZE, "Observed Scene: %s", scene_detail);
    log_event(message);
}

void deduce_clue(const char *clue) {
    char message[EVENT_SIZE];
    snprintf(message, EVENT_SIZE, "Deduced Clue: %s", clue);
    log_event(message);
}

void make_analytical_note(const char *note) {
    char message[EVENT_SIZE];
    snprintf(message, EVENT_SIZE, "Analytical Note: %s", note);
    log_event(message);
}

void close_case(const char *solution) {
    char message[EVENT_SIZE];
    snprintf(message, EVENT_SIZE, "Case Closed: %s", solution);
    log_event(message);
}

int main() {
    // Simulating a day in the life of Sherlock Holmes
    log_event("Starting the day at 221B Baker Street.");

    observe_scene("An unusual visitor arrives at the doorstep.");
    deduce_clue("The visitor seems anxious and impatient.");
    
    make_analytical_note("Note the correlation between anxiety and urgency.");
    log_event("Decided to follow the visitor stealthily.");

    log_event("Watching the visitor's actions closely...");
    observe_scene("The visitor meets a shady character in the alley.");
    deduce_clue("A note was slipped between them.");

    make_analytical_note("Suspicion arises regarding the contents of that note.");
    log_event("Confronted the shady character.");

    observe_scene("A scuffle ensues and the shady character escapes.");
    deduce_clue("The visitor drops a hat while fleeing.");

    make_analytical_note("The hat has a unique insignia, worth investigating.");
    log_event("Started tracing the origins of the hat.");

    close_case("The shady character was a notorious criminal wanted for theft.");
    
    // Display the events logged during the day
    display_events();

    return 0;
}