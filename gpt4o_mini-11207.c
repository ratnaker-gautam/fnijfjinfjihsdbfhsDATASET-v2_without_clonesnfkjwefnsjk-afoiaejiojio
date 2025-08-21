//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

// Log entry structure definition
typedef struct {
    char timestamp[20];
    char log_level[10];
    char message[256];
} LogEntry;

// Function prototypes
void parseLogEntry(const char *line, LogEntry *entry);
void printLogEntry(LogEntry *entry);
void analyzeLogs(const char *filename);

int main(int argc, char *argv[]) {
    // Check command-line arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    // Analyze the logs in the specified file
    analyzeLogs(argv[1]);
    
    return EXIT_SUCCESS;
}

void analyzeLogs(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file '%s': %s\n", filename, strerror(errno));
        exit(EXIT_FAILURE);
    }

    char line[300];
    LogEntry entry;
    int infoCount = 0, warningCount = 0, errorCount = 0;
    
    printf("Analyzing log file: %s\n", filename);
    while (fgets(line, sizeof(line), file) != NULL) {
        parseLogEntry(line, &entry);
        printLogEntry(&entry);
        
        // Count log levels
        if (strcmp(entry.log_level, "INFO") == 0) {
            infoCount++;
        } else if (strcmp(entry.log_level, "WARNING") == 0) {
            warningCount++;
        } else if (strcmp(entry.log_level, "ERROR") == 0) {
            errorCount++;
        }
    }
    
    // Print the summary
    printf("\nLog Summary:\n");
    printf("Total INFO messages: %d\n", infoCount);
    printf("Total WARNING messages: %d\n", warningCount);
    printf("Total ERROR messages: %d\n", errorCount);

    fclose(file);
}

void parseLogEntry(const char *line, LogEntry *entry) {
    // Assumes log format: [timestamp] [level] message
    sscanf(line, "[%19[^]]] [%9[^]]] %[^\n]", entry->timestamp, entry->log_level, entry->message);
}

void printLogEntry(LogEntry *entry) {
    printf("Timestamp: %s | Level: %s | Message: %s\n", entry->timestamp, entry->log_level, entry->message);
}