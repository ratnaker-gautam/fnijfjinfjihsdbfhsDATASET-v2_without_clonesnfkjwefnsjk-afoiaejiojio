//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define DIARY_SIZE 1000
#define ENTRY_SIZE 200

typedef struct {
    char date[20];
    char entry[ENTRY_SIZE];
} diary_entry_t;

typedef struct {
    diary_entry_t entries[DIARY_SIZE];
    int curr_entry;
} diary_t;

void init_diary(diary_t *d) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        strcpy(d->entries[i].date, "");
        strcpy(d->entries[i].entry, "");
    }
    d->curr_entry = 0;
}

void add_entry(diary_t *d, char *date, char *entry) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        if (strcmp(d->entries[i].date, date) == 0) {
            strcpy(d->entries[i].entry, entry);
            return;
        }
    }
    if (i == DIARY_SIZE) {
        printf("Error: Diary is full, cannot add new entry\n");
    }
}

void read_entry(diary_t *d, int index) {
    printf("Diary Entry %d: %s\n", index + 1, d->entries[index].entry);
}

void delete_entry(diary_t *d, int index) {
    int i;
    for (i = index; i < DIARY_SIZE - 1; i++) {
        d->entries[i] = d->entries[i + 1];
    }
    d->entries[DIARY_SIZE - 1].date[0] = '\0';
    d->entries[DIARY_SIZE - 1].entry[0] = '\0';
    d->curr_entry--;
}

int main() {
    diary_t d;
    char date[20];
    char entry[ENTRY_SIZE];

    srand(time(NULL));

    init_diary(&d);

    while (1) {
        printf("Enter date (format: MM/DD/YYYY): ");
        fgets(date, 20, stdin);
        printf("Enter entry: ");
        fgets(entry, ENTRY_SIZE, stdin);

        add_entry(&d, date, entry);

        printf("Current diary entry: %d\n", d.curr_entry + 1);

        if (d.curr_entry == DIARY_SIZE) {
            printf("Diary is full, cannot add more entries\n");
        }
    }

    return 0;
}