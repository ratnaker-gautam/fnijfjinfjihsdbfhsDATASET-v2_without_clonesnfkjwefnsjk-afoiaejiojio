//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: genius
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define DIARY_SIZE 1024
#define ENTRY_SIZE 256

typedef struct {
    char date[16];
    char entry[ENTRY_SIZE];
} diary_entry_t;

typedef struct {
    diary_entry_t entries[DIARY_SIZE];
    int curr_entry;
} diary_t;

void init_diary(diary_t *d) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        memset(d->entries[i].date, 0, 16);
        memset(d->entries[i].entry, 0, ENTRY_SIZE);
    }
    d->curr_entry = 0;
}

void add_entry(diary_t *d, char *date, char *entry) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        if (d->entries[i].date[0] == 0) {
            strcpy(d->entries[i].date, date);
            strcpy(d->entries[i].entry, entry);
            d->curr_entry = i;
            break;
        }
    }
}

void read_entry(diary_t *d, char **date, char **entry) {
    if (d->curr_entry == DIARY_SIZE) {
        printf("No more entries available\n");
        return;
    }
    strcpy(*date, d->entries[d->curr_entry].date);
    strcpy(*entry, d->entries[d->curr_entry].entry);
    d->curr_entry++;
}

int main() {
    diary_t d;
    init_diary(&d);

    char *date_str = "2022-01-01";
    char *entry_str = "First digital diary entry!";
    add_entry(&d, date_str, entry_str);

    date_str = "2022-01-02";
    entry_str = "Second digital diary entry!";
    add_entry(&d, date_str, entry_str);

    read_entry(&d, &date_str, &entry_str);
    printf("%s\n%s\n", date_str, entry_str);

    return 0;
}