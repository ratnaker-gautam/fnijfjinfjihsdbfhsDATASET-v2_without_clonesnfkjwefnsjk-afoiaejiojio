//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 10
#define MAX_LENGTH 256

typedef struct {
    char date[20];
    char entry[MAX_LENGTH];
} entry_t;

entry_t entries[MAX_ENTRIES];
int curr_entry = 0;

void add_entry(char *date, char *entry) {
    if (curr_entry >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached!\n");
        return;
    }

    strcpy(entries[curr_entry].date, date);
    strcpy(entries[curr_entry].entry, entry);

    curr_entry++;
}

void view_entries() {
    printf("Digital Diary\n");

    for (int i = 0; i < curr_entry; i++) {
        printf("%s: %s\n", entries[i].date, entries[i].entry);
    }

    printf("\n");
}

int main() {
    setbuf(stdin, NULL);
    setbuf(stdout, NULL);

    while (1) {
        printf("Enter a date (mm/dd/yyyy): ");
        scanf("%m/%d/%y", &entries[curr_entry].date);

        printf("Enter an entry: ");
        fgets(entries[curr_entry].entry, MAX_LENGTH, stdin);

        add_entry(entries[curr_entry].date, entries[curr_entry].entry);

        view_entries();
    }

    return 0;
}