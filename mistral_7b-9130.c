//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define LOG_FORMAT "%s - %s [%^[^]]*] \"%s%s%s\" %>s %^[^\n]*\n"

typedef struct {
    char client[MAX_LINE_LENGTH];
    char request[MAX_LINE_LENGTH];
    char status[MAX_LINE_LENGTH];
    char size[MAX_LINE_LENGTH];
    char time[MAX_LINE_LENGTH];
} log_entry;

void extract_log_entry(char *line, log_entry *entry) {
    sscanf(line, LOG_FORMAT, entry->client, entry->request, entry->status, entry->size, entry->time);
}

void print_log_entry(log_entry *entry) {
    printf("\n---------------------------------------------\n");
    printf("| Client: %s                                   |\n", entry->client);
    printf("| Request: %s                                  |\n", entry->request);
    printf("| Status: %s                                   |\n", entry->status);
    printf("| Size: %s                                     |\n", entry->size);
    printf("| Time: %s                                     |\n", entry->time);
    printf("---------------------------------------------\n");
}

int main() {
    FILE *log_file;
    char line[MAX_LINE_LENGTH];
    log_entry entry;

    log_file = fopen("access.log", "r");

    if (log_file == NULL) {
        perror("Error opening access.log file.\n");
        exit(EXIT_FAILURE);
    }

    puts("\n===== EXCITING C ACCESS LOG ANALYZER =====\n");

    while (fgets(line, MAX_LINE_LENGTH, log_file)) {
        extract_log_entry(line, &entry);
        print_log_entry(&entry);
    }

    fclose(log_file);

    puts("\n===== LOG ANALYSIS COMPLETED =====\n");
    return EXIT_SUCCESS;
}