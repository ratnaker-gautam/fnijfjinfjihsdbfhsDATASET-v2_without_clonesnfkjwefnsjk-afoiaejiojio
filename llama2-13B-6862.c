//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: genius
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
    int current_entry;
} digital_diary_t;

void init_digital_diary(digital_diary_t* diary) {
    memset(diary, 0, sizeof(digital_diary_t));
    srand(time(NULL));
}

void add_entry(digital_diary_t* diary) {
    char date[20];
    char entry[ENTRY_SIZE];
    struct tm now;

    // Generate a random date
    strftime(date, sizeof(date), "%Y-%m-%d", &now);

    // Generate a random entry
    for (int i = 0; i < ENTRY_SIZE; i++) {
        entry[i] = 'a' + (rand() % 26);
    }

    // Add the entry to the diary
    diary->entries[diary->current_entry] = (diary_entry_t) {
        .date = date,
        .entry = entry
    };
    diary->current_entry++;

    // Check if the diary is full
    if (diary->current_entry >= DIARY_SIZE) {
        diary->current_entry = 0;
    }
}

void display_entries(digital_diary_t* diary) {
    for (int i = 0; i < DIARY_SIZE; i++) {
        printf("%s - %s\n", diary->entries[i].date, diary->entries[i].entry);
    }
}

int main() {
    digital_diary_t diary;
    init_digital_diary(&diary);

    for (int i = 0; i < 10; i++) {
        add_entry(&diary);
    }

    display_entries(&diary);

    return 0;
}