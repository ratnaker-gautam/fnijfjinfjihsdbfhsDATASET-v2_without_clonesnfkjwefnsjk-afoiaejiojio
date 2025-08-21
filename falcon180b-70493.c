//Falcon-180B DATASET v1.0 Category: System event logger ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>

#define MAX_LOG_SIZE 1000
#define LOG_FILE "event_log.txt"

typedef struct {
    char message[100];
    time_t timestamp;
} LogEntry;

void log_event(const char* message) {
    LogEntry entry;
    strncpy(entry.message, message, 100);
    entry.timestamp = time(NULL);

    FILE* log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        return;
    }

    fprintf(log_file, "%s - %s\n", ctime(&entry.timestamp), entry.message);
    fclose(log_file);
}

int main() {
    printf("Starting event logger...\n");

    while (1) {
        sleep(5); // Wait for 5 seconds between events

        log_event("Recursive logger event"); // Log a recursive event

        char filename[20];
        sprintf(filename, "event%d.txt", rand() % 1000); // Generate a random filename

        FILE* event_file = fopen(filename, "w");
        if (event_file == NULL) {
            printf("Error opening event file.\n");
            continue;
        }

        for (int i = 0; i < 10; i++) { // Log 10 events in the event file
            fprintf(event_file, "Event %d\n", i + 1);
        }

        fclose(event_file);
    }

    return 0;
}