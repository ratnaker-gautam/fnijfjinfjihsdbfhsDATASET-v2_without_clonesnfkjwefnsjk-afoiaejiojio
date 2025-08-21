//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024

struct LogEntry {
    char *timestamp;
    char *level;
    char *message;
};

struct LogFile {
    FILE *file;
    char *filename;
};

struct LogParser {
    struct LogFile log_file;
    struct LogEntry *log_entries;
    size_t num_log_entries;
};

struct LogParser *log_parser_new(const char *filename) {
    struct LogParser *parser = malloc(sizeof(struct LogParser));
    if (!parser) {
        return NULL;
    }

    parser->log_file.filename = strdup(filename);
    if (!parser->log_file.filename) {
        free(parser);
        return NULL;
    }

    parser->log_file.file = fopen(filename, "r");
    if (!parser->log_file.file) {
        free(parser->log_file.filename);
        free(parser);
        return NULL;
    }

    return parser;
}

void log_parser_free(struct LogParser *parser) {
    if (!parser) {
        return;
    }

    fclose(parser->log_file.file);
    free(parser->log_file.filename);
    for (size_t i = 0; i < parser->num_log_entries; i++) {
        free(parser->log_entries[i].timestamp);
        free(parser->log_entries[i].level);
        free(parser->log_entries[i].message);
    }
    free(parser->log_entries);
    free(parser);
}

bool log_parser_parse_line(struct LogParser *parser, char *line) {
    char *timestamp = NULL;
    char *level = NULL;
    char *message = NULL;

    // Extract the timestamp
    timestamp = strtok(line, " ");
    if (!timestamp) {
        return false;
    }

    // Extract the level
    level = strtok(NULL, " ");
    if (!level) {
        return false;
    }

    // Extract the message
    message = strtok(NULL, "\n");
    if (!message) {
        return false;
    }

    // Allocate memory for the log entry
    struct LogEntry *log_entry = malloc(sizeof(struct LogEntry));
    if (!log_entry) {
        return false;
    }

    // Copy the timestamp, level, and message into the log entry
    log_entry->timestamp = strdup(timestamp);
    log_entry->level = strdup(level);
    log_entry->message = strdup(message);

    // Add the log entry to the array of log entries
    parser->log_entries = realloc(parser->log_entries, (parser->num_log_entries + 1) * sizeof(struct LogEntry));
    if (!parser->log_entries) {
        free(log_entry);
        return false;
    }

    parser->log_entries[parser->num_log_entries] = *log_entry;
    parser->num_log_entries++;

    return true;
}

void log_parser_print_log_entries(struct LogParser *parser) {
    for (size_t i = 0; i < parser->num_log_entries; i++) {
        printf("%s %s %s\n", parser->log_entries[i].timestamp, parser->log_entries[i].level, parser->log_entries[i].message);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    struct LogParser *parser = log_parser_new(argv[1]);
    if (!parser) {
        fprintf(stderr, "Failed to create log parser\n");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, parser->log_file.file)) {
        log_parser_parse_line(parser, line);
    }

    log_parser_print_log_entries(parser);

    log_parser_free(parser);

    return EXIT_SUCCESS;
}