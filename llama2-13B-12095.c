//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: complete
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
    int curr_entry;
} digital_diary_t;

void init_diary(digital_diary_t *diary) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        diary->entries[i].date[0] = '\0';
        diary->entries[i].entry[0] = '\0';
    }
    diary->curr_entry = 0;
}

void add_entry(digital_diary_t *diary, char *date, char *entry) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        if (diary->entries[i].date[0] == '\0') {
            strcpy(diary->entries[i].date, date);
            strcpy(diary->entries[i].entry, entry);
            diary->curr_entry = i;
            break;
        }
    }
}

void display_entry(digital_diary_t *diary) {
    if (diary->curr_entry < DIARY_SIZE) {
        printf("Date: %s\n", diary->entries[diary->curr_entry].date);
        printf("Entry: %s\n", diary->entries[diary->curr_entry].entry);
    } else {
        printf("No more entries\n");
    }
}

int main() {
    digital_diary_t diary;
    init_diary(&diary);

    char date[20];
    char entry[ENTRY_SIZE];

    // Add some entries
    add_entry(&diary, "January 1st", "New Year's Day");
    add_entry(&diary, "January 2nd", "First snowfall of the year");
    add_entry(&diary, "January 3rd", "First day back to work after holidays");

    // Display the entries
    display_entry(&diary);

    // Add more entries
    add_entry(&diary, "January 4th", "First meeting with new team");
    add_entry(&diary, "January 5th", "First project meeting");
    add_entry(&diary, "January 6th", "First day of coding");

    // Display the entries again
    display_entry(&diary);

    return 0;
}