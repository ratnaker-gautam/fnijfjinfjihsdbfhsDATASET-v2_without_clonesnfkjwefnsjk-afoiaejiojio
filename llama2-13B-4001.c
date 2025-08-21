//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: protected
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100
#define ENTRY_SIZE 256

typedef struct {
    char date[10];
    char entry[ENTRY_SIZE];
} entry_t;

entry_t entries[MAX_ENTRIES];
int curr_entry = 0;

void init_diary() {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        entries[i].date[0] = '\0';
        entries[i].entry[0] = '\0';
    }
}

void add_entry(const char *date, const char *entry) {
    int i;
    for (i = 0; i < curr_entry; i++) {
        if (strcmp(date, entries[i].date) > 0) {
            break;
        }
    }
    if (i == curr_entry) {
        strcpy(entries[i].date, date);
        strcpy(entries[i].entry, entry);
        curr_entry++;
    }
}

void view_entries() {
    int i;
    for (i = 0; i < curr_entry; i++) {
        printf("%s - %s\n", entries[i].date, entries[i].entry);
    }
}

int main() {
    init_diary();

    while (1) {
        char date[10];
        char entry[ENTRY_SIZE];

        printf("Enter date (YYYY-MM-DD): ");
        fgets(date, 10, stdin);
        date[9] = '\0';

        printf("Enter entry: ");
        fgets(entry, ENTRY_SIZE, stdin);
        entry[ENTRY_SIZE - 1] = '\0';

        add_entry(date, entry);

        view_entries();

        printf("Do you want to add another entry? (Y/N): ");
        char choice;
        scanf(" %c", &choice);

        if (choice == 'N') {
            break;
        }
    }

    return 0;
}