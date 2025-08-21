//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 1000
#define ENTRY_SIZE 256

struct diary_entry {
    char date[20];
    char entry[ENTRY_SIZE];
};

struct diary {
    struct diary_entry entries[DIARY_SIZE];
    int current_entry;
};

void init_diary(struct diary *d) {
    for (int i = 0; i < DIARY_SIZE; i++) {
        strcpy(d->entries[i].date, "");
        strcpy(d->entries[i].entry, "");
    }
    d->current_entry = 0;
}

void add_entry(struct diary *d, char *date, char *entry) {
    if (d->current_entry >= DIARY_SIZE) {
        printf("Diary is full! Please delete some entries first.\n");
        return;
    }
    strcpy(d->entries[d->current_entry].date, date);
    strcpy(d->entries[d->current_entry].entry, entry);
    d->current_entry++;
}

void view_entry(struct diary *d, int index) {
    if (index < 0 || index >= DIARY_SIZE) {
        printf("Invalid entry index\n");
        return;
    }
    printf("Date: %s\n", d->entries[index].date);
    printf("Entry: %s\n", d->entries[index].entry);
}

int main() {
    struct diary d;
    init_diary(&d);

    char date[20];
    char entry[ENTRY_SIZE];

    while (1) {
        printf("Enter date (mm/dd/yyyy): ");
        fgets(date, 20, stdin);
        printf("Enter entry: ");
        fgets(entry, ENTRY_SIZE, stdin);

        add_entry(&d, date, entry);

        view_entry(&d, d.current_entry - 1);
    }

    return 0;
}