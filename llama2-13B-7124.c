//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: scientific
// Digital Diary for Scientists

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 50
#define MAX_LENGTH 256

typedef struct {
    char date[20];
    char entry[MAX_LENGTH];
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char *date, char *entry) {
    if (num_entries == MAX_ENTRIES) {
        printf("Digital diary is full, cannot add new entry\n");
        return;
    }
    strcpy(entries[num_entries].date, date);
    strcpy(entries[num_entries].entry, entry);
    num_entries++;
}

void display_entries() {
    int i;
    for (i = 0; i < num_entries; i++) {
        printf("%s - %s\n", entries[i].date, entries[i].entry);
    }
}

int main() {
    setbuf(stdin, NULL);
    setbuf(stdout, NULL);

    while (1) {
        char date[20];
        char entry[MAX_LENGTH];

        printf("Enter date (YYYY-MM-DD): ");
        fgets(date, 20, stdin);
        printf("Enter entry: ");
        fgets(entry, MAX_LENGTH, stdin);

        add_entry(date, entry);

        display_entries();

        printf("Add another entry? (y/n): ");
        char ch = getchar();
        if (ch == 'n') {
            break;
        }
    }

    return 0;
}