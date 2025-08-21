//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 1000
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
    memset(d, 0, sizeof(diary_t));
}

void add_entry(diary_t *d, char *date, char *entry) {
    int i = d->current_entry % DIARY_SIZE;
    strcpy(d->entries[i].date, date);
    strcpy(d->entries[i].entry, entry);
    d->current_entry++;
}

void display_diary(diary_t *d) {
    int i = 0;
    printf("Diary for %s\n", d->entries[i].date);
    while (i < d->current_entry) {
        printf("%s\n", d->entries[i].entry);
        i++;
    }
}

int main() {
    diary_t d;
    init_diary(&d);

    // Add some entries
    add_entry(&d, "2022-01-01", "Woke up early and went for a run.");
    add_entry(&d, "2022-01-02", "Spent the day at the beach with friends.");
    add_entry(&d, "2022-01-03", "Worked on a new project and made good progress.");

    // Display the diary
    display_diary(&d);

    return 0;
}