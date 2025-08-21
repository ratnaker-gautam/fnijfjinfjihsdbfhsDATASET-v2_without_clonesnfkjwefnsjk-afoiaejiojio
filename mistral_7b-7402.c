//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LINE_LEN 1024
#define LOG_FILE_EXT ".log"

// Struct to store log file data
typedef struct {
    char method[8];
    char status[4];
    char uri[128];
    char user_agent[128];
    time_t timestamp;
} LogEntry;

void process_log_file(char *filename) {
    int fd;
    LogEntry log_entry;
    char line[MAX_LINE_LEN];

    fd = open(filename, O_RDONLY);
    if (fd < 0) {
        fprintf(stderr, "Failed to open file: %s\n", filename);
        return;
    }

    // Counting and processing log entries
    int log_entries_count = 0;

    while (fgets(line, MAX_LINE_LEN, fd) != NULL) {
        sscanf(line, "%s %s %s %s %lld", log_entry.method, log_entry.status, log_entry.uri, log_entry.user_agent, &log_entry.timestamp);

        // Processing each log entry
        process_log_entry(&log_entry);
        log_entries_count++;
    }

    close(fd);

    printf("\nTotal log entries processed: %d\n", log_entries_count);
}

void process_log_entry(LogEntry *log_entry) {
    printf("\n---------- Log Entry -----------\n");
    printf("Method: %s\n", log_entry->method);
    printf("Status: %s\n", log_entry->status);
    printf("URI: %s\n", log_entry->uri);
    printf("User Agent: %s\n", log_entry->user_agent);
    printf("Timestamp: %s\n", ctime(&log_entry->timestamp));

    // Analyzing user agent strings
    if (strstr(log_entry->user_agent, "Googlebot") != NULL) {
        printf("Googlebot visited the site!\n");
    }

    if (strstr(log_entry->user_agent, "Bingbot") != NULL) {
        printf("Bingbot visited the site!\n");
    }

    if (strstr(log_entry->user_agent, "SlackBot") != NULL) {
        printf("SlackBot visited the site!\n");
    }

    if (strstr(log_entry->user_agent, "Facebook") != NULL || strstr(log_entry->user_agent, "Instagram") != NULL) {
        printf("Social media visit detected!\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];

    if (strrchr(filename, LOG_FILE_EXT) == NULL) {
        fprintf(stderr, "Invalid log file extension\n");
        return 1;
    }

    process_log_file(filename);
    return 0;
}