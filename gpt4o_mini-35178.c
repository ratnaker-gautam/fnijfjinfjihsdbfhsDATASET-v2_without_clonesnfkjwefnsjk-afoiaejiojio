//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_EVENTS 10
#define LOG_FILE "event_log.txt"

void log_event(const char *event);
void display_events();
const char* get_current_time();

int main() {
    // Array of potential events
    const char *events[MAX_EVENTS] = {
        "User logged in!",
        "User logged out!",
        "System update initiated.",
        "Error: File not found!",
        "New device connected: USB-Bunny!",
        "User changed password, but forgot it already...",
        "File deletion confirmed: Goodbye, my friend!",
        "Scheduled maintenance: Replace light bulbs in server room.",
        "System is feeling sleepy... zZz...",
        "A wizard appeared: Now you must choose your destiny!"
    };
    
    // Opening the log file
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Unable to open log file!");
        return 1;
    }

    // Log 10 random events
    for (int i = 0; i < 10; i++) {
        int random_event_index = rand() % MAX_EVENTS;
        const char *event = events[random_event_index];

        log_event(event);
        // Simulating a sleep between events
        sleep(1);
    }

    fclose(log_file);
    display_events();
    printf("All events have been logged to %s. Feel free to peruse!\n", LOG_FILE);
    return 0;
}

// Log the event to the file with a timestamp
void log_event(const char *event) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file != NULL) {
        fprintf(log_file, "[%s] %s\n", get_current_time(), event);
        fclose(log_file);
    } else {
        perror("Failed to log event!");
    }
}

// Get the current timestamp as a string
const char* get_current_time() {
    static char buffer[20];
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", t);
    return buffer;
}

// Display the events logged in the file
void display_events() {
    FILE *log_file = fopen(LOG_FILE, "r");
    if (log_file == NULL) {
        perror("Unable to read log file!");
        return;
    }

    char line[256];
    printf("\n*** Event Log Output ***\n");
    while (fgets(line, sizeof(line), log_file)) {
        printf("%s", line);
    }
    fclose(log_file);
}