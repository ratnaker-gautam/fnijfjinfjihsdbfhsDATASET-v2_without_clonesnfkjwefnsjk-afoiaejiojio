//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define DIARY_SIZE 1000
#define ENTRY_SIZE 200

typedef struct {
    int day;
    int month;
    int year;
    char entry[ENTRY_SIZE];
} diary_entry_t;

typedef struct {
    diary_entry_t entries[DIARY_SIZE];
    int current_index;
} digital_diary_t;

void initialize_diary(digital_diary_t* diary) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        diary->entries[i].day = 0;
        diary->entries[i].month = 0;
        diary->entries[i].year = 0;
        strcpy(diary->entries[i].entry, "");
    }
    diary->current_index = 0;
}

void add_entry(digital_diary_t* diary, int day, int month, int year, const char* entry) {
    diary->entries[diary->current_index].day = day;
    diary->entries[diary->current_index].month = month;
    diary->entries[diary->current_index].year = year;
    strcpy(diary->entries[diary->current_index].entry, entry);
    diary->current_index++;
    if (diary->current_index >= DIARY_SIZE) {
        diary->current_index = 0;
    }
}

void print_entry(digital_diary_t* diary, int index) {
    printf("Entry %d: %d/%d/%d - %s\n", index, diary->entries[index].day, diary->entries[index].month, diary->entries[index].year, diary->entries[index].entry);
}

int main() {
    digital_diary_t diary;
    initialize_diary(&diary);

    // Add some entries
    add_entry(&diary, 1, 1, 2022, "First entry");
    add_entry(&diary, 2, 2, 2022, "Second entry");
    add_entry(&diary, 3, 3, 2022, "Third entry");

    // Print all entries
    for (int i = 0; i < DIARY_SIZE; i++) {
        print_entry(&diary, i);
    }

    return 0;
}