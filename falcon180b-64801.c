//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char date[11];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* date, char* entry) {
    strcpy(entries[num_entries].date, date);
    strcpy(entries[num_entries].entry, entry);
    num_entries++;
}

void print_entries() {
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", entries[i].date, entries[i].entry);
    }
}

int main() {
    char buffer[MAX_ENTRY_LENGTH];
    char date[11];

    printf("Welcome to your digital diary!\n");

    while (1) {
        printf("Enter a date (YYYY-MM-DD): ");
        fgets(date, 11, stdin);
        strtok(date, "-");
        int year = atoi(date);
        strtok(NULL, "-");
        int month = atoi(date);
        strtok(NULL, "-");
        int day = atoi(date);

        if (year < 2021) {
            printf("Invalid date. Please enter a date after January 1, 2021.\n");
            continue;
        }

        printf("Enter your entry for %s:\n", date);
        fgets(buffer, MAX_ENTRY_LENGTH, stdin);
        buffer[strcspn(buffer, "\n")] = '\0';
        add_entry(date, buffer);
    }

    return 0;
}