//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 500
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
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        if (d->current_entry == DIARY_SIZE - 1) {
            printf("Diary is full! Please delete some entries before adding more.\n");
            return;
        }
        if (strcmp(d->entries[i].date, date) == 0) {
            strcpy(d->entries[i].entry, entry);
            return;
        }
    }
    // If we reach here, it means the date is not already in the diary, so we can add it
    strcpy(d->entries[d->current_entry].date, date);
    strcpy(d->entries[d->current_entry].entry, entry);
    d->current_entry++;
}

void display_diary(diary_t* d) {
    int i;
    for (i = 0; i < d->current_entry; i++) {
        printf("%s: %s\n", d->entries[i].date, d->entries[i].entry);
    }
}

int main() {
    diary_t d;
    init_diary(&d);

    // Add some entries
    add_entry(&d, "2022-01-01", "Woke up early and went for a run.");
    add_entry(&d, "2022-01-02", "Had a productive day at work.");
    add_entry(&d, "2022-01-03", "Went to the gym after work.");

    // Display the diary
    display_diary(&d);

    return 0;
}