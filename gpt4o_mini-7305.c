//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>

#define MAX_LOG_SIZE 1024
#define LOG_FILE "event_log.txt"

// Function to get the current timestamp
char* get_current_time() {
    time_t now;
    time(&now);
    return ctime(&now); // Converts time to string
}

// Function to log events
void log_event(const char* event) {
    FILE *f = fopen(LOG_FILE, "a");
    if (f == NULL) {
        fprintf(stderr, "Error opening log file!\n");
        return;
    }
    fprintf(f, "%s: %s\n", get_current_time(), event);
    fclose(f);
}

// Function to simulate system events
void simulate_events() {
    const char *events[] = {
        "System booted successfully",
        "User logged in",
        "File created: example.txt",
        "File deleted: example.txt",
        "Network connection established",
        "User logged out",
        "System shut down"
    };
    
    // Randomly choose events to log
    srand(time(NULL)); // Seed for random number generation
    for (int i = 0; i < 10; i++) {
        int event_index = rand() % (sizeof(events) / sizeof(events[0]));
        log_event(events[event_index]);
        sleep(1); // Sleep for a second to simulate time between events
    }
}

// Function to display the log file on the screen
void display_log() {
    char line[MAX_LOG_SIZE];
    FILE *f = fopen(LOG_FILE, "r");
    if (f == NULL) {
        fprintf(stderr, "Error opening log file!\n");
        return;
    }
    printf("\n---- Event Log ----\n");
    while (fgets(line, sizeof(line), f)) {
        printf("%s", line);
    }
    fclose(f);
    printf("-------------------\n");
}

int main() {
    printf("🎉 Welcome to the Exciting Event Logger! 🎉\n");
    
    // Clear the log file at the start
    FILE *f = fopen(LOG_FILE, "w");
    if (f != NULL) {
        fclose(f);
    }
    
    // Start simulating events
    simulate_events();
    
    // Display all logged events
    display_log();

    printf("✨ Logging complete! Check the 'event_log.txt' file for details. ✨\n");
    return 0;
}