//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 256

typedef struct {
    char event[MAX_EVENT_LENGTH];
    char timestamp[30];
} EventLog;

void log_event(EventLog *logs, int *count, const char *event) {
    if (*count >= MAX_EVENTS) {
        printf("Log is full, unable to log more events.\n");
        return;
    }

    strcpy(logs[*count].event, event);
    
    time_t now = time(NULL);
    strftime(logs[*count].timestamp, sizeof(logs[*count].timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
    
    (*count)++;
    printf("Event logged: [%s] - %s\n", logs[*count - 1].timestamp, logs[*count - 1].event);
}

void display_logs(const EventLog *logs, int count) {
    printf("\n--- Event Log ---\n");
    for (int i = 0; i < count; i++) {
        printf("[%s] - %s\n", logs[i].timestamp, logs[i].event);
    }
}

void save_logs_to_file(const EventLog *logs, int count, const char *filename) {
    FILE *file = fopen(filename, "w");

    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "[%s] - %s\n", logs[i].timestamp, logs[i].event);
    }

    fclose(file);
    printf("Logs saved to %s successfully!\n", filename);
}

int main() {
    EventLog logs[MAX_EVENTS];
    int event_count = 0;
    char input[MAX_EVENT_LENGTH];
    char filename[50];

    printf("Welcome to the Artistic Event Logger!\n");
    printf("Let your creativity shine through each logged event!\n");

    while (1) {
        printf("\nEnter an event (or type 'exit' to quit, 'show' to display logs, 'save' to save logs): ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            printf("Exiting the logger. Farewell, creator!\n");
            break;
        } else if (strcmp(input, "show") == 0) {
            display_logs(logs, event_count);
        } else if (strcmp(input, "save") == 0) {
            printf("Enter the filename to save logs: ");
            fgets(filename, sizeof(filename), stdin);
            filename[strcspn(filename, "\n")] = 0; // Remove newline character
            save_logs_to_file(logs, event_count, filename);
        } else {
            log_event(logs, &event_count, input);
        }
    }

    return 0;
}