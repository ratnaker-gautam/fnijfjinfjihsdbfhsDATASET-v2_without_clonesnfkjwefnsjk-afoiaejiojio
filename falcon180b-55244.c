//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_LINE_LENGTH 1024
#define MAX_LOG_ENTRIES 1000
#define MAX_NUM_OF_KEYS 10

typedef struct {
    char key[MAX_NUM_OF_KEYS][MAX_LOG_LINE_LENGTH];
    int num_of_keys;
    int value;
} LogEntry;

int main(int argc, char *argv[]) {
    FILE *log_file;
    char log_line[MAX_LOG_LINE_LENGTH];
    int num_of_entries = 0;
    LogEntry log_entries[MAX_LOG_ENTRIES];

    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    while (fgets(log_line, MAX_LOG_LINE_LENGTH, log_file)!= NULL) {
        if (num_of_entries >= MAX_LOG_ENTRIES) {
            printf("Maximum number of log entries reached.\n");
            fclose(log_file);
            return 1;
        }

        int i = 0;
        char *token = strtok(log_line, " ");
        while (token!= NULL) {
            if (i >= MAX_NUM_OF_KEYS) {
                printf("Maximum number of keys reached.\n");
                fclose(log_file);
                return 1;
            }
            strcpy(log_entries[num_of_entries].key[i], token);
            i++;
            token = strtok(NULL, " ");
        }

        log_entries[num_of_entries].num_of_keys = i;
        log_entries[num_of_entries].value = atoi(log_line);
        num_of_entries++;
    }

    fclose(log_file);

    printf("Number of log entries: %d\n", num_of_entries);

    for (int i = 0; i < num_of_entries; i++) {
        printf("Log entry %d:\n", i+1);
        printf("Keys: ");
        for (int j = 0; j < log_entries[i].num_of_keys; j++) {
            printf("%s ", log_entries[i].key[j]);
        }
        printf("\nValue: %d\n\n", log_entries[i].value);
    }

    return 0;
}