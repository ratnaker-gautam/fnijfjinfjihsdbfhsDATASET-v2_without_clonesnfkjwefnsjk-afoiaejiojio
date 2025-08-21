//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_STR_LEN 100
#define MAX_ENTRIES 100
#define MAX_ENTRY_LEN 500

struct entry {
    char date[MAX_STR_LEN];
    char type[MAX_ENTRY_LEN];
    char details[MAX_ENTRY_LEN];
};

void add_entry(struct entry* entries, int num_entries, char* date, char* type, char* details) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    strncpy(entries[num_entries].date, date, MAX_STR_LEN);
    strncpy(entries[num_entries].type, type, MAX_ENTRY_LEN);
    strncpy(entries[num_entries].details, details, MAX_ENTRY_LEN);

    num_entries++;
}

void print_entries(struct entry* entries, int num_entries) {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Date\tType\tDetails\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%s\t%s\n", entries[i].date, entries[i].type, entries[i].details);
    }
}

int main() {
    char input[MAX_ENTRY_LEN];
    char date[MAX_STR_LEN];
    struct entry entries[MAX_ENTRIES];
    int num_entries = 0;

    printf("Welcome to the Fitness Tracker!\n");

    while (1) {
        printf("Enter an activity (e.g. 'running','swimming'): ");
        fgets(input, MAX_ENTRY_LEN, stdin);

        char* type = strtok(input, " ");
        if (type == NULL) {
            printf("Error: Invalid input.\n");
            continue;
        }

        time_t now = time(NULL);
        strftime(date, MAX_STR_LEN, "%Y-%m-%d", localtime(&now));

        add_entry(entries, num_entries, date, type, input);
    }

    return 0;
}