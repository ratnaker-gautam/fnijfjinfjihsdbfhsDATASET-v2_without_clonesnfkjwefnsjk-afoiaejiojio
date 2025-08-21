//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of events that can be stored in the time travel log
#define MAX_EVENTS 100

// Define the maximum length of an event description
#define MAX_EVENT_DESCRIPTION_LENGTH 100

// Define the structure of an event in the time travel log
typedef struct {
    time_t timestamp;
    char description[MAX_EVENT_DESCRIPTION_LENGTH];
} Event;

// Initialize the time travel log
Event time_travel_log[MAX_EVENTS];
int num_events = 0;

// Function to add an event to the time travel log
void add_event(time_t timestamp, char *description) {
    // Check if the time travel log is full
    if (num_events >= MAX_EVENTS) {
        printf("Error: Time travel log is full.\n");
        return;
    }

    // Add the event to the time travel log
    time_travel_log[num_events].timestamp = timestamp;
    strcpy(time_travel_log[num_events].description, description);
    num_events++;
}

// Function to print the time travel log
void print_time_travel_log() {
    // Print the header of the time travel log
    printf("Time Travel Log\n");
    printf("--------------------------------------------------\n");
    printf("Timestamp\t\tDescription\n");

    // Print each event in the time travel log
    for (int i = 0; i < num_events; i++) {
        printf("%s\t\t%s\n", ctime(&time_travel_log[i].timestamp), time_travel_log[i].description);
    }

    // Print the footer of the time travel log
    printf("--------------------------------------------------\n");
}

// Function to time travel to a specific timestamp
void time_travel(time_t timestamp) {
    // Check if the timestamp is valid
    if (timestamp < 0) {
        printf("Error: Invalid timestamp.\n");
        return;
    }

    // Set the current time to the specified timestamp
    time_t current_time = timestamp;

    // Print a message to indicate that time travel has occurred
    printf("Time travel successful.\n");
    printf("Current time: %s\n", ctime(&current_time));

    // Update the time travel log with the current time
    add_event(current_time, "Time travel to the past.");
}

// Function to get the current time
time_t get_current_time() {
    // Get the current time from the system clock
    time_t current_time = time(NULL);

    // Return the current time
    return current_time;
}

// Main function
int main() {
    // Initialize the time travel log with some initial events
    add_event(get_current_time(), "Start of time travel log.");
    add_event(get_current_time(), "Time travel to the future.");
    add_event(get_current_time(), "Time travel to the past.");

    // Print the time travel log
    print_time_travel_log();

    // Get the user's input
    char input[100];
    printf("Enter a command (time travel, print log, or quit): ");
    scanf("%s", input);

    // Process the user's input
    while (strcmp(input, "quit") != 0) {
        if (strcmp(input, "time travel") == 0) {
            // Get the timestamp to time travel to
            time_t timestamp;
            printf("Enter a timestamp (YYYY-MM-DD HH:MM:SS): ");
            scanf("%s", input);

            // Convert the timestamp to a time_t value
            struct tm tm;
            strptime(input, "%Y-%m-%d %H:%M:%S", &tm);
            timestamp = mktime(&tm);

            // Time travel to the specified timestamp
            time_travel(timestamp);
        } else if (strcmp(input, "print log") == 0) {
            // Print the time travel log
            print_time_travel_log();
        } else {
            // Print an error message
            printf("Error: Invalid command.\n");
        }

        // Get the user's input
        printf("Enter a command (time travel, print log, or quit): ");
        scanf("%s", input);
    }

    // Print a message to indicate that the program is quitting
    printf("Quitting time travel simulator.\n");

    // Return 0 to indicate that the program exited successfully
    return 0;
}