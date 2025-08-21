//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_ENTRY_SIZE 1024
#define DIARY_FILE_NAME "chronicles.dat"

struct diary_entry {
    int day;
    int month;
    int year;
    char entry[DIARY_ENTRY_SIZE];
};

struct diary {
    int num_entries;
    struct diary_entry entries[10];
};

void init_diary(struct diary *d) {
    d->num_entries = 0;
}

void add_entry(struct diary *d, int day, int month, int year, const char *entry) {
    if (d->num_entries == sizeof(d->entries) / sizeof(d->entries[0])) {
        printf("Diary full! Cannot add another entry.\n");
        return;
    }

    d->entries[d->num_entries].day = day;
    d->entries[d->num_entries].month = month;
    d->entries[d->num_entries].year = year;
    strcpy(d->entries[d->num_entries].entry, entry);
    d->num_entries++;
}

void view_diary(struct diary *d) {
    printf("Here lie the chronicles of yore:\n");
    for (int i = 0; i < d->num_entries; i++) {
        printf("Day %d, Month %d, Year %d: %s\n",
               d->entries[i].day, d->entries[i].month, d->entries[i].year, d->entries[i].entry);
    }
}

int main() {
    struct diary d;
    init_diary(&d);

    add_entry(&d, 1, 2, 3018, "Began my quest for the Holy Grail");
    add_entry(&d, 2, 3, 3018, "Met Sir Lancelot, the bravest knight");
    add_entry(&d, 3, 4, 3018, "Slew the dragon and claimed the castle");
    add_entry(&d, 4, 5, 3018, "Won the heart of the fair maiden");

    view_diary(&d);

    return 0;
}