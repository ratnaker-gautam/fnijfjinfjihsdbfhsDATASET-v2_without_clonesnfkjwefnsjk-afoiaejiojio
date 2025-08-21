//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 500
#define ENTRY_SIZE 200

struct diary_entry {
    char date[20];
    char entry[ENTRY_SIZE];
};

struct diary {
    struct diary_entry entries[DIARY_SIZE];
    int curr_entry;
};

void init_diary(struct diary *d) {
    memset(d, 0, sizeof(struct diary));
}

void add_entry(struct diary *d, char *date, char *entry) {
    if (d->curr_entry >= DIARY_SIZE) {
        printf("Error: Diary full! Please delete some entries first.\n");
        return;
    }
    strcpy(d->entries[d->curr_entry].date, date);
    strcpy(d->entries[d->curr_entry].entry, entry);
    d->curr_entry++;
}

void view_entry(struct diary *d, int index) {
    if (index < 0 || index >= DIARY_SIZE) {
        printf("Error: Invalid entry index!\n");
        return;
    }
    printf("---%s---%s\n", d->entries[index].date, d->entries[index].entry);
}

void delete_entry(struct diary *d, int index) {
    if (index < 0 || index >= DIARY_SIZE) {
        printf("Error: Invalid entry index!\n");
        return;
    }
    memmove(d->entries + index, d->entries + index + 1,
             (DIARY_SIZE - index - 1) * sizeof(struct diary_entry));
    d->curr_entry--;
}

int main() {
    struct diary d;
    char date[20];
    char entry[ENTRY_SIZE];

    init_diary(&d);

    while (1) {
        printf("Enter date (mm/dd/yy): ");
        scanf("%19s", date);
        printf("Enter entry: ");
        scanf("%19s", entry);
        add_entry(&d, date, entry);
    }

    return 0;
}