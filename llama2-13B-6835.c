//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: medieval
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
    memset(d, 0, sizeof(struct diary));
    strcpy(d->entries[0].date, "Present Day");
    strcpy(d->entries[0].entry, "");
    d->current_entry = 0;
}

void add_entry(struct diary *d, char *date, char *entry) {
    if (d->current_entry >= DIARY_SIZE) {
        printf("Diary full, cannot add another entry\n");
        return;
    }
    strcpy(d->entries[d->current_entry].date, date);
    strcpy(d->entries[d->current_entry].entry, entry);
    d->current_entry++;
}

void view_entry(struct diary *d, int entry_num) {
    if (entry_num < 0 || entry_num >= DIARY_SIZE) {
        printf("Invalid entry number\n");
        return;
    }
    printf("Entry %d: %s\n", entry_num + 1, d->entries[entry_num].entry);
}

void delete_entry(struct diary *d, int entry_num) {
    if (entry_num < 0 || entry_num >= DIARY_SIZE) {
        printf("Invalid entry number\n");
        return;
    }
    memmove(d->entries + entry_num, d->entries + entry_num + 1,
             (DIARY_SIZE - entry_num - 1) * sizeof(struct diary_entry));
    d->current_entry--;
}

int main() {
    struct diary d;
    init_diary(&d);

    char date[20];
    char entry[ENTRY_SIZE];

    while (1) {
        printf("Enter date (format: yyyy-mm-dd): ");
        fgets(date, 20, stdin);
        printf("Enter entry: ");
        fgets(entry, ENTRY_SIZE, stdin);

        add_entry(&d, date, entry);

        view_entry(&d, d.current_entry - 1);

        printf("Delete entry %d? (y/n): ", d.current_entry);
        char answer;
        scanf("%c", &answer);
        if (answer == 'y') {
            delete_entry(&d, d.current_entry - 1);
        }
    }

    return 0;
}