//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: retro
// Retro Digital Diary v1.0
// (C) 2023 by Your Name

#include <stdio.h>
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
    memset(d, 0, sizeof(struct diary));
}

void add_entry(struct diary *d, char *date, char *entry) {
    if (d->current_entry >= DIARY_SIZE) {
        printf("Error: Diary is full!\n");
        return;
    }
    strcpy(d->entries[d->current_entry].date, date);
    strcpy(d->entries[d->current_entry].entry, entry);
    d->current_entry++;
}

void print_diary(struct diary *d) {
    printf("--- Retro Digital Diary ---\n");
    for (int i = 0; i < d->current_entry; i++) {
        printf("%s: %s\n", d->entries[i].date, d->entries[i].entry);
    }
    printf("\n--- End of Diary ---\n");
}

int main() {
    struct diary d;
    init_diary(&d);

    // Add some entries
    add_entry(&d, "2023-02-01", "Woke up early and went for a run.");
    add_entry(&d, "2023-02-02", "Spent the day at the beach with friends.");
    add_entry(&d, "2023-02-03", "Worked on a new project and made good progress.");

    // Print the diary
    print_diary(&d);

    return 0;
}