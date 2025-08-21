//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOGS 1000
#define LOG_BUFFER_SIZE 256

typedef struct {
    char timestamp[20];
    char message[LOG_BUFFER_SIZE];
} LogEntry;

typedef struct {
    LogEntry entries[MAX_LOGS];
    int count;
} Log;

void initialize_log(Log *log) {
    log->count = 0;
}

void add_log(Log *log, const char *message) {
    if (log->count >= MAX_LOGS) {
        printf("Log capacity exceeded, cannot add new entry!\n");
        return;
    }

    // Get the current time
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);

    // Format the time as YYYY-MM-DD HH:MM:SS
    strftime(log->entries[log->count].timestamp, sizeof(log->entries[log->count].timestamp), "%Y-%m-%d %H:%M:%S", tm_info);
    
    // Add the message to the log
    strncpy(log->entries[log->count].message, message, LOG_BUFFER_SIZE - 1);
    log->entries[log->count].message[LOG_BUFFER_SIZE - 1] = '\0';  // Ensure null-termination

    log->count++;
}

void display_logs(const Log *log) {
    printf("----- Post-Apocalyptic Log -----\n");
    for (int i = 0; i < log->count; i++) {
        printf("[%s] %s\n", log->entries[i].timestamp, log->entries[i].message);
    }
    printf("-------------------------------\n");
}

void filter_logs(const Log *log, const char *keyword) {
    printf("----- Filtered Logs Containing '%s' -----\n", keyword);
    for (int i = 0; i < log->count; i++) {
        if (strstr(log->entries[i].message, keyword) != NULL) {
            printf("[%s] %s\n", log->entries[i].timestamp, log->entries[i].message);
        }
    }
    printf("-----------------------------------\n");
}

void save_logs_to_file(const Log *log, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Failed to open file for writing: %s\n", filename);
        return;
    }

    for (int i = 0; i < log->count; i++) {
        fprintf(file, "[%s] %s\n", log->entries[i].timestamp, log->entries[i].message);
    }

    fclose(file);
    printf("Logs saved to %s\n", filename);
}

int main() {
    Log apocalypticLog;
    initialize_log(&apocalypticLog);

    // Simulating a scenario in a post-apocalyptic world
    add_log(&apocalypticLog, "Found supplies in an abandoned building.");
    add_log(&apocalypticLog, "Encountered a hostile faction at the old library.");
    add_log(&apocalypticLog, "Made a fire to keep warm during the cold night.");
    add_log(&apocalypticLog, "Scavenged the ruins of the city for food.");
    add_log(&apocalypticLog, "Lost a friend to a raider ambush.");
    add_log(&apocalypticLog, "Discovered a hidden cave with fresh water.");

    // Display all logs
    display_logs(&apocalypticLog);

    // Filter logs containing the word 'fire'
    filter_logs(&apocalypticLog, "fire");

    // Save logs to a file
    save_logs_to_file(&apocalypticLog, "apocalyptic_log.txt");

    return 0;
}