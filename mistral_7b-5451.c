//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

typedef struct {
    char timestamp[20];
    char level[10];
    char message[256];
} LogEntry;

void parse_log_entry(char *line, LogEntry *entry) {
    sscanf(line, "%s %s %[^:]:%s", entry->timestamp, entry->level, entry->message);
}

bool is_valid_log_entry(char *line) {
    char log_entry[1024];
    strcpy(log_entry, line);
    char timestamp[20], level[10], message[256];
    LogEntry entry;

    parse_log_entry(line, &entry);

    if (strlen(entry.timestamp) < 15 || strlen(entry.level) < 5 || strlen(entry.message) < 1) {
        return false;
    }

    return true;
}

int count_lines_in_file(FILE *file) {
    char buffer[1024];
    int count = 0;

    while (fgets(buffer, sizeof(buffer), file)) {
        count++;
    }

    rewind(file);
    return count;
}

void print_log_entries(LogEntry *entries, int count) {
    for (int i = 0; i < count; i++) {
        printf("[%s] [%s] %s\n", entries[i].timestamp, entries[i].level, entries[i].message);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");

    if (!file) {
        perror("Error opening file");
        return 1;
    }

    int num_entries = count_lines_in_file(file);
    LogEntry *entries = malloc(num_entries * sizeof(LogEntry));

    for (int i = 0; i < num_entries; i++) {
        fgets(entries[i].timestamp, sizeof(entries[i].timestamp), file);
        fgets(entries[i].level, sizeof(entries[i].level), file);
        fgets(entries[i].message, sizeof(entries[i].message), file);

        if (!is_valid_log_entry(entries[i].timestamp)) {
            free(entries);
            fclose(file);
            return 1;
        }
    }

    print_log_entries(entries, num_entries);

    free(entries);
    fclose(file);

    return 0;
}