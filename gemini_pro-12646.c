//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <inttypes.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *line;
    size_t line_length;
    time_t timestamp;
    char *host;
    char *request;
    int status_code;
    size_t bytes_sent;
} log_entry;

log_entry *parse_log_entry(char *line) {
    log_entry *entry = malloc(sizeof(log_entry));
    if (!entry) {
        return NULL;
    }

    entry->line = strdup(line);
    if (!entry->line) {
        free(entry);
        return NULL;
    }

    entry->line_length = strlen(line);

    // Parse the timestamp
    char *timestamp_str = strtok(line, " ");
    if (!timestamp_str) {
        free(entry->line);
        free(entry);
        return NULL;
    }

    struct tm tm;
    if (!strptime(timestamp_str, "%d/%b/%Y:%H:%M:%S %z", &tm)) {
        free(entry->line);
        free(entry);
        return NULL;
    }

    entry->timestamp = mktime(&tm);

    // Parse the host
    char *host_str = strtok(NULL, " ");
    if (!host_str) {
        free(entry->line);
        free(entry);
        return NULL;
    }

    entry->host = strdup(host_str);
    if (!entry->host) {
        free(entry->line);
        free(entry);
        return NULL;
    }

    // Parse the request
    char *request_str = strtok(NULL, " ");
    if (!request_str) {
        free(entry->line);
        free(entry);
        return NULL;
    }

    entry->request = strdup(request_str);
    if (!entry->request) {
        free(entry->line);
        free(entry);
        return NULL;
    }

    // Parse the status code
    char *status_code_str = strtok(NULL, " ");
    if (!status_code_str) {
        free(entry->line);
        free(entry);
        return NULL;
    }

    entry->status_code = atoi(status_code_str);

    // Parse the bytes sent
    char *bytes_sent_str = strtok(NULL, " ");
    if (!bytes_sent_str) {
        free(entry->line);
        free(entry);
        return NULL;
    }

    entry->bytes_sent = atoll(bytes_sent_str);

    return entry;
}

void free_log_entry(log_entry *entry) {
    free(entry->line);
    free(entry->host);
    free(entry->request);
    free(entry);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <logfile>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *logfile = fopen(argv[1], "r");
    if (!logfile) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, logfile)) {
        log_entry *entry = parse_log_entry(line);
        if (!entry) {
            fprintf(stderr, "Failed to parse log entry: %s", line);
            continue;
        }

        // Process the log entry

        free_log_entry(entry);
    }

    fclose(logfile);

    return EXIT_SUCCESS;
}