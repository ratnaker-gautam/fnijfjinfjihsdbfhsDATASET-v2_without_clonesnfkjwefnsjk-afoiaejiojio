//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 1024
#define ENTRY_SIZE 256

typedef struct {
    char date[20];
    char entry[ENTRY_SIZE];
} diary_entry_t;

typedef struct {
    diary_entry_t entries[DIARY_SIZE];
    int current_index;
} diary_t;

void init_diary(diary_t* d) {
    memset(d, 0, sizeof(diary_t));
    srand(time(NULL));
    for (int i = 0; i < DIARY_SIZE; i++) {
        snprintf(d->entries[i].date, sizeof(d->entries[i].date), "%s", ctime(&i));
        d->entries[i].entry[0] = 0;
    }
    d->current_index = 0;
}

void add_entry(diary_t* d, const char* entry) {
    diary_entry_t* new_entry = &d->entries[d->current_index];
    strcpy(new_entry->entry, entry);
    new_entry->date[0] = 0;
    d->current_index++;
    if (d->current_index >= DIARY_SIZE) {
        d->current_index = 0;
    }
}

void print_diary(diary_t* d) {
    for (int i = 0; i < DIARY_SIZE; i++) {
        printf("%s\n", d->entries[i].date);
        printf("%s\n", d->entries[i].entry);
    }
}

int main() {
    diary_t d;
    init_diary(&d);

    add_entry(&d, "First entry!");
    add_entry(&d, "Second entry!");
    add_entry(&d, "Third entry!");

    print_diary(&d);

    return 0;
}