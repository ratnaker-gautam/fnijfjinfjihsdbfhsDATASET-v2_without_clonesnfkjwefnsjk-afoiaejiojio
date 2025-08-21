//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: active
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

void init_diary(digital_diary_t* diary) {
    for (int i = 0; i < DIARY_SIZE; i++) {
        diary->entries[i].date[0] = '\0';
        diary->entries[i].entry[0] = '\0';
    }
    diary->current_entry = 0;
}

void add_entry(digital_diary_t* diary, char* date, char* entry) {
    if (diary->current_entry >= DIARY_SIZE) {
        printf("Error: Diary is full. Please delete some entries before adding new ones.\n");
        return;
    }
    strcpy(diary->entries[diary->current_entry].date, date);
    strcpy(diary->entries[diary->current_entry].entry, entry);
    diary->current_entry++;
}

void view_entry(digital_diary_t* diary, int entry_num) {
    if (entry_num < 0 || entry_num >= DIARY_SIZE) {
        printf("Error: Invalid entry number. Please try again.\n");
        return;
    }
    printf("Entry %d: %s\n", entry_num + 1, diary->entries[entry_num].entry);
}

void delete_entry(digital_diary_t* diary, int entry_num) {
    if (entry_num < 0 || entry_num >= DIARY_SIZE) {
        printf("Error: Invalid entry number. Please try again.\n");
        return;
    }
    memset(&diary->entries[entry_num], 0, sizeof(diary->entries[entry_num]));
    diary->current_entry--;
}

int main() {
    digital_diary_t diary;
    init_diary(&diary);

    // Add some entries
    add_entry(&diary, "2023-02-01", "Woke up early and went for a run.");
    add_entry(&diary, "2023-02-02", "Had a productive day at work.");
    add_entry(&diary, "2023-02-03", "Went out with friends for dinner.");

    // View some entries
    view_entry(&diary, 1);
    view_entry(&diary, 2);

    // Delete some entries
    delete_entry(&diary, 1);
    delete_entry(&diary, 2);

    // View the remaining entries
    view_entry(&diary, 0);
    view_entry(&diary, 1);

    return 0;
}