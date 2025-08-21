//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

int compare_dates(const void *a, const void *b) {
    Entry *entry1 = (Entry *)a;
    Entry *entry2 = (Entry *)b;
    return strcmp(entry1->date, entry2->date);
}

void add_entry(Entry *entries[], int num_entries, char *date, char *entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    entries[num_entries] = malloc(sizeof(Entry));
    strcpy(entries[num_entries]->date, date);
    strcpy(entries[num_entries]->entry, entry);
    num_entries++;
}

void print_entries(Entry *entries, int num_entries) {
    qsort(entries, num_entries, sizeof(Entry), compare_dates);

    for (int i = 0; i < num_entries; i++) {
        printf("%s:\n%s\n", entries[i].date, entries[i].entry);
    }
}

int main() {
    char input[MAX_ENTRY_LENGTH];
    char date[20];
    Entry entries[MAX_ENTRIES];
    int num_entries = 0;

    while (1) {
        printf("Enter a date (YYYY-MM-DD): ");
        fgets(date, sizeof(date), stdin);

        if (strlen(date)!= 19 ||!isdigit(date[4]) ||!isdigit(date[7]) ||!isdigit(date[10])) {
            printf("Invalid date format.\n");
            continue;
        }

        printf("Enter your entry:\n");
        fgets(input, sizeof(input), stdin);

        add_entry(entries, num_entries, date, input);
    }

    return 0;
}