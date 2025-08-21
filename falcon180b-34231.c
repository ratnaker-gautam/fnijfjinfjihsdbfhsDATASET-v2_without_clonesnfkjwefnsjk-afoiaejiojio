//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_SIZE 5000

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_SIZE];
} diary_entry;

void add_entry(diary_entry *entries, int num_entries, char date[20], char entry[MAX_ENTRY_SIZE]) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].date, date) == 0) {
            strcpy(entries[i].entry, entry);
            return;
        }
    }
    strcpy(entries[num_entries].date, date);
    strcpy(entries[num_entries].entry, entry);
    num_entries++;
}

void display_entries(diary_entry *entries, int num_entries) {
    int i;
    for (i = 0; i < num_entries; i++) {
        printf("%s:\n%s\n\n", entries[i].date, entries[i].entry);
    }
}

int main() {
    diary_entry entries[MAX_ENTRIES];
    int num_entries = 0;
    char input[MAX_ENTRY_SIZE];
    char date[20];
    char *token;
    time_t now;
    struct tm *tm;

    time(&now);
    tm = localtime(&now);
    strftime(date, 20, "%Y-%m-%d", tm);

    while (1) {
        printf("Enter a diary entry for %s:\n", date);
        fgets(input, MAX_ENTRY_SIZE, stdin);
        if (strlen(input) == 0) {
            printf("Empty entry. Skipping.\n");
            continue;
        }
        if (num_entries == MAX_ENTRIES) {
            printf("Maximum number of entries reached. Exiting.\n");
            break;
        }
        token = strtok(input, "\n");
        while (token!= NULL) {
            add_entry(entries, num_entries, date, token);
            token = strtok(NULL, "\n");
        }
        num_entries++;
    }

    printf("Diary entries for %s:\n", date);
    display_entries(entries, num_entries);

    return 0;
}