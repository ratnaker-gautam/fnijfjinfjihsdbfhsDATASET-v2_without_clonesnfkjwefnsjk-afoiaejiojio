//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 100

typedef struct {
    char entry[MAX_ENTRY_LENGTH];
    int count;
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void read_log_file(char* filename) {
    FILE* log_file = fopen(filename, "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file %s\n", filename);
        exit(1);
    }

    char line[MAX_ENTRY_LENGTH];
    while (fgets(line, MAX_ENTRY_LENGTH, log_file)!= NULL) {
        int i = 0;
        while (isspace(line[i])) {
            i++;
        }
        if (line[i] == '\0') {
            continue;
        }
        for (int j = i; j < strlen(line); j++) {
            if (!isalnum(line[j])) {
                line[j] = '\0';
            }
        }
        for (int k = 0; k < num_entries; k++) {
            if (strcmp(entries[k].entry, line) == 0) {
                entries[k].count++;
                break;
            }
        }
        if (num_entries == MAX_ENTRIES) {
            printf("Error: Maximum number of entries reached\n");
            exit(1);
        }
        strcpy(entries[num_entries].entry, line);
        entries[num_entries].count = 1;
        num_entries++;
    }

    fclose(log_file);
}

void print_results() {
    printf("Results:\n");
    printf("----------------------------\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%-40s %10d\n", entries[i].entry, entries[i].count);
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        exit(1);
    }

    char* log_filename = argv[1];
    read_log_file(log_filename);
    print_results();

    return 0;
}