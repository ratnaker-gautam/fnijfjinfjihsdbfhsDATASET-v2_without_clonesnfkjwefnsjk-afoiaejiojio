//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_ENTRIES 100
#define MAX_MESSAGE_LENGTH 256

typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    time_t timestamp;
} LogEntry;

typedef struct {
    LogEntry entries[MAX_LOG_ENTRIES];
    int count;
} EventLogger;

void initialize_logger(EventLogger *logger) {
    logger->count = 0;
}

void record_event(EventLogger *logger, const char *message) {
    if (logger->count < MAX_LOG_ENTRIES) {
        strncpy(logger->entries[logger->count].message, message, MAX_MESSAGE_LENGTH - 1);
        logger->entries[logger->count].message[MAX_MESSAGE_LENGTH - 1] = '\0';
        logger->entries[logger->count].timestamp = time(NULL);
        logger->count++;
    } else {
        printf("Alas! The log hath reached its limit, unable to record further events.\n");
    }
}

void display_logs(const EventLogger *logger) {
    printf("\n--- Chronicle of Events ---\n");
    for (int i = 0; i < logger->count; i++) {
        char time_buffer[26];
        struct tm* tm_info;

        tm_info = localtime(&logger->entries[i].timestamp);
        strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", tm_info);

        printf("[%s] %s\n", time_buffer, logger->entries[i].message);
    }
    printf("---------------------------\n");
}

void save_logs_to_file(const EventLogger *logger, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("The quill hath failed to write to the scroll");
        return;
    }
    for (int i = 0; i < logger->count; i++) {
        char time_buffer[26];
        struct tm* tm_info;

        tm_info = localtime(&logger->entries[i].timestamp);
        strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", tm_info);
        fprintf(file, "[%s] %s\n", time_buffer, logger->entries[i].message);
    }
    fclose(file);
    printf("The scroll hath been inscribed to '%s'.\n", filename);
}

int main() {
    EventLogger logger;
    char command[MAX_MESSAGE_LENGTH];

    initialize_logger(&logger);
    printf("Welcome, noble scribe, to the Event Log of the Realm!\n");

    while (1) {
        printf("\nPlease inscribe thy event (or type 'exit' to depart): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            break;
        }
        record_event(&logger, command);
    }

    display_logs(&logger);
    save_logs_to_file(&logger, "event_log.txt");

    printf("Farewell! The events of the day are recorded for posterity.\n");
    return 0;
}