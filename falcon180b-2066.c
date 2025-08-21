//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 1000

typedef struct {
    char ip[16];
    char method[10];
    char url[256];
    char user_agent[256];
    int status_code;
    int bytes_sent;
    char timestamp[32];
} LogEntry;

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <log_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        fclose(log_file);
        return 1;
    }

    LogEntry log_entries[MAX_LOG_ENTRIES];
    int num_entries = 0;

    char line[MAX_LOG_ENTRY_LENGTH];
    while (fgets(line, MAX_LOG_ENTRY_LENGTH, log_file)!= NULL) {
        if (num_entries >= MAX_LOG_ENTRIES) {
            printf("Maximum number of log entries reached.\n");
            break;
        }

        LogEntry *entry = &log_entries[num_entries];
        memset(entry, 0, sizeof(LogEntry));

        char *token = strtok(line, " ");
        while (token!= NULL) {
            if (strcmp(token, "-") == 0) {
                // Skip empty fields
            } else if (strcmp(token, "- -") == 0) {
                // Skip empty fields
            } else if (strcmp(token, "[") == 0) {
                // Skip date and time field
            } else {
                int field_len = strlen(token);
                if (field_len > MAX_LOG_ENTRY_LENGTH - 1) {
                    printf("Log entry field too long.\n");
                    break;
                }

                strncpy(entry->ip, token, MAX_LOG_ENTRY_LENGTH - 1);
                entry->ip[MAX_LOG_ENTRY_LENGTH - 1] = '\0';
                break;
            }

            token = strtok(NULL, " ");
        }

        num_entries++;
    }

    fclose(log_file);
    fclose(output_file);

    return 0;
}