//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_MAX_ENTRIES 10
#define DIARY_ENTRY_SIZE 256

typedef struct {
    char date[20];
    char entry[DIARY_ENTRY_SIZE];
} diary_entry_t;

typedef struct {
    diary_entry_t entries[DIARY_MAX_ENTRIES];
    int current_entry;
} diary_t;

void diary_init(diary_t* diary) {
    int i;
    for (i = 0; i < DIARY_MAX_ENTRIES; i++) {
        diary->entries[i].date[0] = '\0';
        diary->entries[i].entry[0] = '\0';
    }
    diary->current_entry = 0;
}

void diary_add_entry(diary_t* diary, char* date, char* entry) {
    int i;
    for (i = 0; i < DIARY_MAX_ENTRIES; i++) {
        if (diary->entries[i].date[0] == '\0') {
            strcpy(diary->entries[i].date, date);
            strcpy(diary->entries[i].entry, entry);
            diary->current_entry = i;
            return;
        }
    }
    printf("Error: Diary is full! Please delete some entries first.\n");
}

void diary_print_entry(diary_t* diary) {
    if (diary->current_entry != -1) {
        printf("Today's entry: %s\n", diary->entries[diary->current_entry].entry);
    } else {
        printf("No entries yet! Come back soon to add some :)\n");
    }
}

int main() {
    diary_t diary;
    char date[20];
    char entry[DIARY_ENTRY_SIZE];

    diary_init(&diary);

    // Add some entries
    diary_add_entry(&diary, "January 1st", "Happy New Year!");
    diary_add_entry(&diary, "January 2nd", "Went to the beach and had a blast!");
    diary_add_entry(&diary, "January 3rd", "Met a new friend at the park.");

    // Print the current entry
    diary_print_entry(&diary);

    // Go back in time and print previous entries
    diary.current_entry = 1;
    diary_print_entry(&diary);
    diary.current_entry = 0;

    return 0;
}