//Falcon-180B DATASET v1.0 Category: System event logger ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1000
#define LOG_FILE "system_log.txt"

typedef struct {
    time_t timestamp;
    char event[100];
} LogEntry;

char* get_timestamp() {
    time_t now = time(NULL);
    char* timestamp = ctime(&now);
    return timestamp;
}

void write_to_log(LogEntry entry) {
    FILE* log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    fprintf(log_file, "%s - %s\n", entry.timestamp, entry.event);
    fclose(log_file);
}

int main() {
    printf("Starting system event logger...\n");
    srand(time(NULL));

    LogEntry log_entry;
    while (1) {
        int event_type = rand() % 5; // Generate random event type between 0 and 4
        switch (event_type) {
            case 0:
                strcpy(log_entry.event, "System started");
                break;
            case 1:
                strcpy(log_entry.event, "User logged in");
                break;
            case 2:
                strcpy(log_entry.event, "File created");
                break;
            case 3:
                strcpy(log_entry.event, "File deleted");
                break;
            case 4:
                strcpy(log_entry.event, "System shutdown");
                break;
        }

        log_entry.timestamp = time(NULL);
        write_to_log(log_entry);

        printf("%s\n", log_entry.event);

        sleep(1);
    }

    return 0;
}