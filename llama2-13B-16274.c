//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define ENTRY_SIZE 256

struct entry {
    char date[20];
    char entry[256];
};

typedef struct entry entry_t;

entry_t entries[MAX_ENTRIES];
int curr_entry = 0;

void init() {
    memset(entries, 0, sizeof(entries));
}

void add_entry(const char *date, const char *entry) {
    entry_t new_entry;
    strcpy(new_entry.date, date);
    strcpy(new_entry.entry, entry);
    entries[curr_entry++] = new_entry;
    if (curr_entry >= MAX_ENTRIES) {
        curr_entry = 0;
    }
}

void view() {
    printf("Digital Diary\n");
    for (int i = 0; i < MAX_ENTRIES; i++) {
        printf("Date: %s\n", entries[i].date);
        printf("Entry: %s\n", entries[i].entry);
    }
}

int main() {
    init();
    while (1) {
        char date[20];
        char entry[256];
        printf("Enter date (mm/dd/yy): ");
        fgets(date, 20, stdin);
        printf("Enter entry: ");
        fgets(entry, 256, stdin);
        add_entry(date, entry);
        view();
    }
    return 0;
}