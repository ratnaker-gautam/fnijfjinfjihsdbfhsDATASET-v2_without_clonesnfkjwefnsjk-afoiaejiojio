//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define DIARY_SIZE 1024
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
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        strcpy(d->entries[i].date, " ");
        d->entries[i].entry[0] = '\0';
    }
    d->current_entry = 0;
}

void add_entry(diary_t *d, char *date, char *entry) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        if (d->current_entry == i) {
            strcpy(d->entries[i].date, date);
            strcat(d->entries[i].entry, entry);
            break;
        }
    }
    if (i == DIARY_SIZE) {
        printf("Error: Diary full, cannot add new entry\n");
    }
}

void read_entry(diary_t *d, char **date, char **entry) {
    if (d->current_entry == -1) {
        printf("Error: No entries found\n");
    } else {
        *date = d->entries[d->current_entry].date;
        *entry = d->entries[d->current_entry].entry;
    }
    d->current_entry++;
}

int main() {
    diary_t d;
    char date[20];
    char entry[ENTRY_SIZE];

    init_diary(&d);

    while (1) {
        printf("Enter date (mm/dd/yyyy): ");
        fgets(date, 20, stdin);
        printf("Enter entry: ");
        fgets(entry, ENTRY_SIZE, stdin);

        add_entry(&d, date, entry);

        read_entry(&d, date, entry);

        if (d.current_entry == DIARY_SIZE) {
            printf("Error: Diary full, cannot read more entries\n");
        }
    }

    return 0;
}