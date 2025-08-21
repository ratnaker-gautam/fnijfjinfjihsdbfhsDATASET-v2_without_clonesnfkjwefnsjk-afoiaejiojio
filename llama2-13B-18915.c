//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DAY_LENGTH 24 * 60 * 60
#define ENTRY_LENGTH 256

typedef struct {
    char date[20];
    char entry[ENTRY_LENGTH];
} entry_t;

typedef struct {
    entry_t entries[30];
    int num_entries;
} diary_t;

void init_diary(diary_t *d) {
    memset(d, 0, sizeof(diary_t));
    strcpy(d->entries[0].date, "");
    strcpy(d->entries[0].entry, "");
    d->num_entries = 0;
}

void add_entry(diary_t *d, char *date, char *entry) {
    if (d->num_entries == sizeof(d->entries) / sizeof(d->entries[0])) {
        printf("Diary is full. Please delete some entries before adding more.\n");
        return;
    }
    strcpy(d->entries[d->num_entries].date, date);
    strcpy(d->entries[d->num_entries].entry, entry);
    d->num_entries++;
}

void display_diary(diary_t *d) {
    printf("Diary Entries:\n");
    for (int i = 0; i < d->num_entries; i++) {
        printf("%s: %s\n", d->entries[i].date, d->entries[i].entry);
    }
}

int main() {
    diary_t d;
    init_diary(&d);

    // Add some entries
    add_entry(&d, "2023-03-01", "Went to the park and saw a squirrel");
    add_entry(&d, "2023-03-02", "Had a productive day at work");
    add_entry(&d, "2023-03-03", "Went to the movies with friends");

    // Display the diary
    display_diary(&d);

    // Add a new entry on March 4th
    char date[] = "2023-03-04";
    char entry[] = "Went to the gym and did a workout";
    add_entry(&d, date, entry);

    // Display the updated diary
    display_diary(&d);

    return 0;
}