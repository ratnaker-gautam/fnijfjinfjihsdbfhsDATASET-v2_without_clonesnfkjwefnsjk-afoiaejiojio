//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define DIARY_SIZE 10000
#define ENTRY_SIZE 256

typedef struct {
    char date[20];
    char entry[ENTRY_SIZE];
} diary_entry_t;

typedef struct {
    diary_entry_t entries[DIARY_SIZE];
    int current_entry;
} diary_t;

void init_diary(diary_t* d) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        strcpy(d->entries[i].date, "");
        strcpy(d->entries[i].entry, "");
    }
    d->current_entry = 0;
}

void add_entry(diary_t* d, char* date, char* entry) {
    if (d->current_entry >= DIARY_SIZE) {
        printf("Diary is full. Please delete some entries first.\n");
        return;
    }
    strcpy(d->entries[d->current_entry].date, date);
    strcpy(d->entries[d->current_entry].entry, entry);
    d->current_entry++;
}

void view_entry(diary_t* d, int index) {
    if (index < 0 || index >= DIARY_SIZE) {
        printf("Invalid entry index\n");
        return;
    }
    printf("Date: %s\n", d->entries[index].date);
    printf("Entry: %s\n", d->entries[index].entry);
}

int main() {
    diary_t d;
    init_diary(&d);

    // Add some entries
    add_entry(&d, "2022-01-01", "First entry");
    add_entry(&d, "2022-01-02", "Second entry");
    add_entry(&d, "2022-01-03", "Third entry");

    // View an entry
    view_entry(&d, 1);

    return 0;
}