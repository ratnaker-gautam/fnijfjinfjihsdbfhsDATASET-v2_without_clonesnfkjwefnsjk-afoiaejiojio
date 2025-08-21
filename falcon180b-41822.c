//Falcon-180B DATASET v1.0 Category: System event logger ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILE "event.log"
#define MAX_LOG_EVENTS 1000
#define MAX_LOG_EVENT_LEN 1024

// Log event structure
typedef struct {
    time_t timestamp;
    char message[MAX_LOG_EVENT_LEN];
} LogEvent;

// Function to write a log event to file
void write_log_event(LogEvent event) {
    FILE *log_file = fopen(LOG_FILE, "a");

    if (log_file!= NULL) {
        fprintf(log_file, "%ld - %s\n", event.timestamp, event.message);
        fclose(log_file);
    }
}

// Function to read log events from file
void read_log_events(void) {
    FILE *log_file = fopen(LOG_FILE, "r");
    char line[MAX_LOG_EVENT_LEN];
    LogEvent event;

    if (log_file!= NULL) {
        while (fgets(line, MAX_LOG_EVENT_LEN, log_file)!= NULL) {
            sscanf(line, "%ld - %s", &event.timestamp, event.message);
            printf("%s\n", event.message);
        }
        fclose(log_file);
    }
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Log an event
    LogEvent event = { time(NULL), "Program started" };
    write_log_event(event);

    // Simulate program activity
    int i;
    for (i = 0; i < 10; i++) {
        char message[64];
        sprintf(message, "Activity %d completed", i);
        LogEvent activity_event = { time(NULL), message };
        write_log_event(activity_event);

        int random_number = rand() % 100;
        if (random_number < 50) {
            char error_message[64];
            sprintf(error_message, "Error %d occurred", random_number);
            LogEvent error_event = { time(NULL), error_message };
            write_log_event(error_event);
        }
    }

    // Log an event
    event.message[0] = '\0';
    strcat(event.message, "Program ended");
    write_log_event(event);

    // Read log events
    read_log_events();

    return 0;
}