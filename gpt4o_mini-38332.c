//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOGS 1000
#define LOG_LINE_LEN 256

typedef struct {
    char timestamp[20];
    char level[10];
    char message[LOG_LINE_LEN];
} LogEntry;

LogEntry logs[MAX_LOGS];
int log_count = 0;

void add_log(const char *level, const char *message) {
    if (log_count >= MAX_LOGS) {
        printf("Log limit reached.\n");
        return;
    }
    
    time_t now = time(NULL);
    struct tm *tm_now = localtime(&now);
    
    strftime(logs[log_count].timestamp, sizeof(logs[log_count].timestamp), "%Y-%m-%d %H:%M:%S", tm_now);
    strncpy(logs[log_count].level, level, sizeof(logs[log_count].level) - 1);
    strncpy(logs[log_count].message, message, sizeof(logs[log_count].message) - 1);
    
    log_count++;
}

void display_logs() {
    for (int i = 0; i < log_count; i++) {
        printf("[%s] [%s] %s\n", logs[i].timestamp, logs[i].level, logs[i].message);
    }
}

void write_logs_to_file(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Could not open file for writing.\n");
        return;
    }
    for (int i = 0; i < log_count; i++) {
        fprintf(file, "[%s] [%s] %s\n", logs[i].timestamp, logs[i].level, logs[i].message);
    }
    fclose(file);
}

void read_logs_from_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Could not open file for reading.\n");
        return;
    }
    
    char line[LOG_LINE_LEN];
    while (fgets(line, sizeof(line), file) && log_count < MAX_LOGS) {
        sscanf(line, "[%[^]] [%[^]] %[^]]\n", logs[log_count].timestamp, logs[log_count].level, logs[log_count].message);
        log_count++;
    }
    fclose(file);
}

void filter_logs_by_level(const char *filter_level) {
    for (int i = 0; i < log_count; i++) {
        if (strcmp(logs[i].level, filter_level) == 0) {
            printf("[%s] [%s] %s\n", logs[i].timestamp, logs[i].level, logs[i].message);
        }
    }
}

int main() {
    add_log("INFO", "Application Started");
    add_log("DEBUG", "Debugging Application");
    add_log("INFO", "Processing Data");
    add_log("ERROR", "Error Processing Data");
    add_log("DEBUG", "Data Processed Successfully");
    add_log("INFO", "Application Ended");

    printf("All logs:\n");
    display_logs();
    
    const char *filename = "logs.txt";
    write_logs_to_file(filename);
    printf("\nLogs written to %s\n", filename);

    // Clear current logs
    log_count = 0;

    printf("Reading logs from file:\n");
    read_logs_from_file(filename);
    display_logs();

    printf("\nFiltering logs by level 'ERROR':\n");
    filter_logs_by_level("ERROR");

    return 0;
}