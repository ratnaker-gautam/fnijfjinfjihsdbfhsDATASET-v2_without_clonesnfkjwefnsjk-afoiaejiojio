//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
} digital_diary_t;

void init_diary(digital_diary_t* d) {
    for (int i = 0; i < DIARY_SIZE; i++) {
        d->entries[i].date[0] = '\0';
        d->entries[i].entry[0] = '\0';
    }
    d->curr_entry = 0;
}

void add_entry(digital_diary_t* d, char* date, char* entry) {
    if (d->curr_entry == DIARY_SIZE) {
        printf("Digital Diary is Full!\n");
        return;
    }
    strcpy(d->entries[d->curr_entry].date, date);
    strcpy(d->entries[d->curr_entry].entry, entry);
    d->curr_entry++;
}

void display_entries(digital_diary_t* d) {
    for (int i = 0; i < d->curr_entry; i++) {
        printf("%s - %s\n", d->entries[i].date, d->entries[i].entry);
    }
}

int main() {
    digital_diary_t d;
    init_diary(&d);

    add_entry(&d, "2023-02-20", "Went to the park and saw a squirrel");
    add_entry(&d, "2023-02-21", "Had a delicious breakfast at home");
    add_entry(&d, "2023-02-22", "Went to the library and studied for exams");

    display_entries(&d);

    return 0;
}