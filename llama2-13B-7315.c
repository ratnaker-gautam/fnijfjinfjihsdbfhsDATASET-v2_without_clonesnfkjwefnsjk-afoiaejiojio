//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 1000
#define ENTRY_SIZE 256

typedef struct {
    char date[20];
    char entry[ENTRY_SIZE];
} diary_entry_t;

typedef struct {
    diary_entry_t entries[DIARY_SIZE];
    int current_entry;
} diary_t;

void init_diary(diary_t *d) {
    memset(d, 0, sizeof(diary_t));
    strcpy(d->entries[0].date, "Today");
    strcpy(d->entries[0].entry, "No entry yet");
    d->current_entry = 0;
}

void add_entry(diary_t *d, const char *date, const char *entry) {
    if (d->current_entry >= DIARY_SIZE) {
        printf("Error: Diary is full, cannot add new entry.\n");
        return;
    }
    strcpy(d->entries[d->current_entry].date, date);
    strcpy(d->entries[d->current_entry].entry, entry);
    d->current_entry++;
}

void display_diary(diary_t *d) {
    printf("Diary for %s\n", d->entries[0].date);
    for (int i = 1; i < d->current_entry; i++) {
        printf("  %s\n", d->entries[i].entry);
    }
}

int main() {
    diary_t *d = malloc(sizeof(diary_t));
    init_diary(d);

    // Add some entries
    add_entry(d, "January 1st", "New Year's Day");
    add_entry(d, "January 2nd", "Happy birthday to me!");
    add_entry(d, "January 3rd", "First day of the new year, yay!");

    // Display the diary
    display_diary(d);

    // Free the memory
    free(d);

    return 0;
}