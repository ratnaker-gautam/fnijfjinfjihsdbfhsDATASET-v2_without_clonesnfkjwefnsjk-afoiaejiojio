//Falcon-180B DATASET v1.0 Category: System event logger ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1000
#define LOG_FILE_NAME "event_log.txt"

typedef struct {
    char event_type[50];
    char event_description[200];
    time_t event_time;
} Event;

Event event_log[MAX_LOG_SIZE];
int event_count = 0;

void add_event(char* event_type, char* event_description) {
    event_log[event_count].event_type[0] = '\0';
    strncat(event_log[event_count].event_type, event_type, 49);
    event_log[event_count].event_description[0] = '\0';
    strncat(event_log[event_count].event_description, event_description, 199);
    event_log[event_count].event_time = time(NULL);
    event_count++;
}

void write_to_log_file() {
    FILE* log_file = fopen(LOG_FILE_NAME, "w");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return;
    }

    for (int i = 0; i < event_count; i++) {
        fprintf(log_file, "Event Type: %s\nEvent Description: %s\nEvent Time: %s", event_log[i].event_type, event_log[i].event_description, ctime(&event_log[i].event_time));
    }

    fclose(log_file);
}

void read_from_log_file() {
    FILE* log_file = fopen(LOG_FILE_NAME, "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return;
    }

    char line[300];
    while (fgets(line, 300, log_file)!= NULL) {
        printf("%s", line);
    }

    fclose(log_file);
}

int main() {
    add_event("System Start", "The system has started.");
    add_event("User Login", "A user has logged in.");
    add_event("File Open", "A file has been opened.");
    add_event("File Save", "A file has been saved.");
    add_event("File Close", "A file has been closed.");
    add_event("System Shutdown", "The system has shut down.");

    write_to_log_file();
    read_from_log_file();

    return 0;
}