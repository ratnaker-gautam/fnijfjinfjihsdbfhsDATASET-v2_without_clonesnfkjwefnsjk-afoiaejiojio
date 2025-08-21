//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define ENTRY_SIZE 100

typedef struct {
    char date[20];
    char entry[100];
} entry_t;

entry_t entries[MAX_ENTRIES];
int curr_entry = 0;

void add_entry(char *date, char *entry) {
    entry_t new_entry;
    strcpy(new_entry.date, date);
    strcpy(new_entry.entry, entry);
    entries[curr_entry] = new_entry;
    curr_entry++;
}

void print_entries() {
    int i;
    for (i = 0; i < curr_entry; i++) {
        printf("%s - %s\n", entries[i].date, entries[i].entry);
    }
}

int main() {
    setbuf(stdin, NULL);
    setbuf(stdout, NULL);

    while (1) {
        char date[20];
        char entry[100];

        printf("Enter date (mm/dd/yy): ");
        fgets(date, 20, stdin);
        printf("Enter entry: ");
        fgets(entry, 100, stdin);

        add_entry(date, entry);

        printf("Entries so far:\n");
        print_entries();

        printf("Do you want to add another entry? (y/n): ");
        char ch = getchar();

        if (ch == 'n') {
            break;
        }
    }

    return 0;
}