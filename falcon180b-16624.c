//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_LINES 1000
#define MAX_LINE_LENGTH 80

typedef struct {
    char ip[16];
    char method[10];
    char url[100];
    int status_code;
} log_entry;

int main() {
    FILE *log_file;
    char line[MAX_LINE_LENGTH];
    log_entry log_entries[MAX_LOG_LINES];
    int num_entries = 0;

    log_file = fopen("access.log", "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, log_file)!= NULL) {
        if (num_entries >= MAX_LOG_LINES) {
            printf("Error: Log file contains more than %d entries.\n", MAX_LOG_LINES);
            exit(1);
        }
        strcpy(log_entries[num_entries].ip, line);
        sscanf(line, "%*s %*s %*s [%15s] %*s %d", log_entries[num_entries].url);
        log_entries[num_entries].status_code = atoi(line + strlen(log_entries[num_entries].url) + 1);
        num_entries++;
    }

    fclose(log_file);

    printf("Log analysis:\n");
    printf("-----------------------------\n");
    printf("Total entries: %d\n", num_entries);
    printf("IP addresses:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\n", log_entries[i].ip);
    }
    printf("URLs:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\n", log_entries[i].url);
    }
    printf("Status codes:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%d\n", log_entries[i].status_code);
    }

    return 0;
}