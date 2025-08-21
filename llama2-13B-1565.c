//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 1000 // size of the diary in bytes
#define ENTRY_SIZE 100 // size of each entry in bytes

typedef struct {
    int day; // day of the year
    int month; // month of the year
    int year; // year
    char entry[ENTRY_SIZE]; // entry text
} diary_entry_t;

typedef struct {
    diary_entry_t entries[DIARY_SIZE]; // array of diary entries
    int top; // index of the next available entry
} diary_t;

void init_diary(diary_t *d) {
    memset(d, 0, sizeof(diary_t));
    d->top = 0;
}

void add_entry(diary_t *d, char *text) {
    if (d->top == DIARY_SIZE) {
        printf("Diary is full! Please delete some entries before adding more.\n");
        return;
    }
    diary_entry_t *e = &d->entries[d->top];
    strcpy(e->entry, text);
    e->day = (int)time(NULL) % 365;
    e->month = (int)time(NULL) / 365;
    e->year = (int)time(NULL);
    d->top++;
}

void display_diary(diary_t *d) {
    printf("Diary:\n");
    for (int i = 0; i < d->top; i++) {
        diary_entry_t *e = &d->entries[i];
        printf("%d %d %d: %s\n", e->day, e->month, e->year, e->entry);
    }
}

int main() {
    diary_t d;
    init_diary(&d);

    char text[ENTRY_SIZE];
    printf("Enter a message: ");
    fgets(text, sizeof(text), stdin);
    add_entry(&d, text);

    display_diary(&d);

    return 0;
}