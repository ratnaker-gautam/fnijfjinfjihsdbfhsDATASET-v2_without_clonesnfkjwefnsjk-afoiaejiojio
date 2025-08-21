//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define ENTRY_SIZE 256

typedef struct {
    char date[20];
    char entry[ENTRY_SIZE];
} entry_t;

entry_t entries[MAX_ENTRIES];
int curr_entry = 0;

void add_entry(const char *date, const char *entry) {
    entry_t new_entry;
    strcpy(new_entry.date, date);
    strcpy(new_entry.entry, entry);
    entries[curr_entry++] = new_entry;
}

void view_entries() {
    printf("Digital Diary\n");
    for (int i = 0; i < curr_entry; i++) {
        printf("%s - %s\n", entries[i].date, entries[i].entry);
    }
}

int main() {
    setbuf(stdin, NULL);
    setbuf(stdout, NULL);

    // Initialize the digital diary
    for (int i = 0; i < MAX_ENTRIES; i++) {
        entries[i].date[0] = '\0';
        entries[i].entry[0] = '\0';
    }

    // Add entries
    add_entry("Today", "Went to the park and played fetch with my dog");
    add_entry("Yesterday", "Went on a hike and saw some beautiful scenery");
    add_entry("Tomorrow", "Have a big meeting at work");

    // View the entries
    view_entries();

    return 0;
}