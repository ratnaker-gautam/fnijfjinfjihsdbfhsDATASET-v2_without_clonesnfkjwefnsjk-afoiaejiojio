//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1024
#define TIMESTAMP_SIZE 20

// Structure to hold individual log entry
typedef struct {
    char timestamp[TIMESTAMP_SIZE];
    char log_level[10];
    char message[MAX_LOG_SIZE];
} LogEntry;

// Function prototypes
void parse_log_file(const char *filename);
void extract_log_data(char *line, LogEntry *entry);
void print_log_entry(const LogEntry *entry);
void filter_logs(LogEntry *entries, int count, const char *filter_level);
void display_logs(LogEntry *entries, int count);

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <logfile> <filter_level>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *logfile = argv[1];
    const char *filter_level = argv[2];

    parse_log_file(logfile);
    return EXIT_SUCCESS;
}

void parse_log_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LOG_SIZE];
    LogEntry entries[100];
    int count = 0;

    while (fgets(line, sizeof(line), file) && count < 100) {
        extract_log_data(line, &entries[count]);
        count++;
    }

    fclose(file);

    filter_logs(entries, count, "ERROR");
    printf("\nFiltered logs of type 'ERROR':\n");
    display_logs(entries, count);
}

void extract_log_data(char *line, LogEntry *entry) {
    sscanf(line, "%19s %9s %1023[^\n]", entry->timestamp, entry->log_level, entry->message);
}

void print_log_entry(const LogEntry *entry) {
    printf("[%s] [%s] %s\n", entry->timestamp, entry->log_level, entry->message);
}

void filter_logs(LogEntry *entries, int count, const char *filter_level) {
    printf("Filtering logs with level: %s\n", filter_level);
    for (int i = 0; i < count; i++) {
        if (strcmp(entries[i].log_level, filter_level) == 0) {
            print_log_entry(&entries[i]);
        }
    }
}

void display_logs(LogEntry *entries, int count) {
    for (int i = 0; i < count; i++) {
        print_log_entry(&entries[i]);
    }
}

// Additional functions might include ones for sorting,
// searching, or further filtering logs based on different criteria.