//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct log_entry {
    char *timestamp;
    char *message;
    int level;
};

struct log_parser {
    FILE *file;
    struct log_entry *entries;
    int num_entries;
};

struct log_parser *log_parser_new(const char *filename) {
    struct log_parser *parser = malloc(sizeof(struct log_parser));
    if (!parser) {
        return NULL;
    }
    parser->file = fopen(filename, "r");
    if (!parser->file) {
        free(parser);
        return NULL;
    }
    parser->entries = NULL;
    parser->num_entries = 0;
    return parser;
}

void log_parser_free(struct log_parser *parser) {
    if (parser->file) {
        fclose(parser->file);
    }
    if (parser->entries) {
        for (int i = 0; i < parser->num_entries; i++) {
            free(parser->entries[i].timestamp);
            free(parser->entries[i].message);
        }
        free(parser->entries);
    }
    free(parser);
}

int log_parser_parse(struct log_parser *parser) {
    char line[1024];
    while (fgets(line, sizeof(line), parser->file)) {
        char *timestamp = strtok(line, " ");
        char *message = strtok(NULL, "\n");
        if (!timestamp || !message) {
            continue;
        }
        struct log_entry entry = {timestamp, message, 0};
        parser->entries = realloc(parser->entries, sizeof(struct log_entry) * (parser->num_entries + 1));
        parser->entries[parser->num_entries++] = entry;
    }
    return 0;
}

void log_parser_print(struct log_parser *parser) {
    for (int i = 0; i < parser->num_entries; i++) {
        printf("%s %s\n", parser->entries[i].timestamp, parser->entries[i].message);
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <logfile>\n", argv[0]);
        return 1;
    }
    struct log_parser *parser = log_parser_new(argv[1]);
    if (!parser) {
        fprintf(stderr, "Error: could not open log file\n");
        return 1;
    }
    if (log_parser_parse(parser)) {
        fprintf(stderr, "Error: could not parse log file\n");
        log_parser_free(parser);
        return 1;
    }
    log_parser_print(parser);
    log_parser_free(parser);
    return 0;
}