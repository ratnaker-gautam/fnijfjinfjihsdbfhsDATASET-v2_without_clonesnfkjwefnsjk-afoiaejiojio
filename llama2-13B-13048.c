//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: brave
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
} digital_diary_t;

void init_digital_diary(digital_diary_t *dd) {
    memset(dd, 0, sizeof(digital_diary_t));
    srand(time(NULL));
}

void add_entry(digital_diary_t *dd, char *date, char *entry) {
    if (dd->current_entry == DIARY_SIZE) {
        printf("Digital diary is full! Deleting oldest entry...\n");
        memmove(dd->entries, dd->entries + 1, (DIARY_SIZE - 1) * sizeof(diary_entry_t));
        dd->current_entry--;
    }
    strcpy(dd->entries[dd->current_entry].date, date);
    strcpy(dd->entries[dd->current_entry].entry, entry);
    dd->current_entry++;
}

void display_entries(digital_diary_t *dd) {
    printf("Digital Diary (%d entries)\n", dd->current_entry);
    for (int i = 0; i < dd->current_entry; i++) {
        printf("[%s] %s\n", dd->entries[i].date, dd->entries[i].entry);
    }
}

int main() {
    digital_diary_t dd;
    init_digital_diary(&dd);

    // Add some entries
    add_entry(&dd, "2023-02-01", "Woke up early and went for a run.");
    add_entry(&dd, "2023-02-02", "Had a productive day at work and made some new friends.");
    add_entry(&dd, "2023-02-03", "Learned a new skill and got a promotion at work.");

    // Display the entries
    display_entries(&dd);

    return 0;
}