//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: active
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

void init_diary(digital_diary_t *diary) {
    memset(diary->entries, 0, sizeof(diary->entries));
    diary->current_entry = 0;
}

void add_entry(digital_diary_t *diary, char *date, char *entry) {
    if (diary->current_entry == DIARY_SIZE) {
        printf("Error: Diary is full, cannot add new entry\n");
        return;
    }

    strcpy(diary->entries[diary->current_entry].date, date);
    strcpy(diary->entries[diary->current_entry].entry, entry);
    diary->current_entry++;
}

void display_entry(digital_diary_t *diary) {
    printf("Diary Entries:\n");
    for (int i = 0; i < diary->current_entry; i++) {
        printf("Date: %s\n", diary->entries[i].date);
        printf("Entry: %s\n", diary->entries[i].entry);
    }
}

int main() {
    digital_diary_t diary;
    char date[20];
    char entry[ENTRY_SIZE];

    init_diary(&diary);

    // Add entries
    add_entry(&diary, "January 1st", "New Year's Day");
    add_entry(&diary, "January 2nd", "First snow of the year");
    add_entry(&diary, "January 3rd", "Went to the movies");

    // Display entries
    display_entry(&diary);

    return 0;
}