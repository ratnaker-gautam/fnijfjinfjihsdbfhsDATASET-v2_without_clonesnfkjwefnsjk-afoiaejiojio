//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char method[10];
    char url[100];
    int status_code;
    char user_agent[50];
    long bytes_sent;
    time_t timestamp;
} log_entry;

void parse_log(char *line, log_entry *entry) {
    sscanf(line, "%s %s %d %s %ld %ld",
           entry->method, entry->url, &entry->status_code,
           entry->user_agent, &entry->bytes_sent, &entry->timestamp);
}

int main() {
    FILE *fp = fopen("access.log", "r");
    char line[1024];
    log_entry current_entry, previous_entry;
    int first_entry = 1;

    if (fp == NULL) {
        perror("Could not open file");
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (first_entry) {
            parse_log(line, &current_entry);
            first_entry = 0;
            continue;
        }

        parse_log(line, &previous_entry);

        if (strcmp(current_entry.method, previous_entry.method) != 0) {
            if (previous_entry.bytes_sent > current_entry.bytes_sent) {
                printf("Method '%s' went from %ld bytes to %ld bytes\n",
                       previous_entry.method, previous_entry.bytes_sent,
                       current_entry.bytes_sent);
            }
        }

        current_entry = previous_entry;
    }

    fclose(fp);
    return 0;
}