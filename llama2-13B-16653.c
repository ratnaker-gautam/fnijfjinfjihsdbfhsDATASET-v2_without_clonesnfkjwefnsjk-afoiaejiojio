//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define DIARY_SIZE 1000 // size of the diary in bytes
#define ENTRY_SIZE 100 // size of each entry in bytes

typedef struct {
    int day; // day of the month (1-31)
    int month; // month of the year (1-12)
    int year; // year (1900-2099)
    char entry[ENTRY_SIZE]; // entry text
} diary_entry_t;

typedef struct {
    diary_entry_t entries[DIARY_SIZE]; // array of diary entries
    int top; // index of the topmost entry
    int bottom; // index of the bottommost entry
} diary_t;

void init_diary(diary_t* d) {
    d->top = 0;
    d->bottom = 0;
    for (int i = 0; i < DIARY_SIZE; i++) {
        d->entries[i].day = i % 31;
        d->entries[i].month = (i / 31) % 12;
        d->entries[i].year = (i / 365) % 100;
        strcpy(d->entries[i].entry, "");
    }
}

void add_entry(diary_t* d, const char* text) {
    int i = d->top;
    if (i == DIARY_SIZE) {
        printf("Diary is full! Skipping entry.\n");
        return;
    }
    strcpy(d->entries[i].entry, text);
    d->top++;
    if (d->top == DIARY_SIZE) {
        d->bottom++;
    }
}

void print_diary(diary_t* d) {
    for (int i = 0; i < d->bottom; i++) {
        printf("%2d %3d %4d: %s\n", d->entries[i].day, d->entries[i].month, d->entries[i].year, d->entries[i].entry);
    }
}

int main() {
    diary_t d;
    init_diary(&d);

    add_entry(&d, "First entry");
    add_entry(&d, "Second entry");
    add_entry(&d, "Third entry");

    print_diary(&d);

    return 0;
}