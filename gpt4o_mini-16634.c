//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENT_SIZE 256

void log_event(const char *event);
void get_timestamp(char *buffer, size_t size);

int main() {
    char event[MAX_EVENT_SIZE];
    int running = 1;

    printf("Simple System Event Logger\n");
    printf("Type 'exit' to quit\n");
    
    while (running) {
        printf("Enter event description: ");
        fgets(event, sizeof(event), stdin);

        // Remove newline character if present
        size_t len = strlen(event);
        if (len > 0 && event[len - 1] == '\n') {
            event[len - 1] = '\0';
        }

        if (strcmp(event, "exit") == 0) {
            running = 0;
        } else {
            log_event(event);
        }
    }

    printf("Exiting event logger. Goodbye!\n");
    return 0;
}

void log_event(const char *event) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Failed to open log file");
        return;
    }

    char timestamp[20];
    get_timestamp(timestamp, sizeof(timestamp));

    fprintf(file, "[%s] %s\n", timestamp, event);
    fclose(file);

    printf("Event logged: [%s] %s\n", timestamp, event);
}

void get_timestamp(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", tm_info);
}