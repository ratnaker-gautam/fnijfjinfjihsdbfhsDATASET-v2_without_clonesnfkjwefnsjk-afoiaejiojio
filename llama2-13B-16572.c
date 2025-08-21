//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 10000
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
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        diary->entries[i].date[0] = '\0';
        diary->entries[i].entry[0] = '\0';
    }
    diary->current_entry = 0;
}

void add_entry(digital_diary_t* diary, char* date, char* entry) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        if (diary->entries[i].date[0] == '\0') {
            strcpy(diary->entries[i].date, date);
            strcpy(diary->entries[i].entry, entry);
            diary->current_entry = i;
            break;
        }
    }
}

void print_entry(digital_diary_t* diary) {
    if (diary->current_entry >= 0 && diary->current_entry < DIARY_SIZE) {
        printf("Date: %s\nEntry: %s\n", diary->entries[diary->current_entry].date, diary->entries[diary->current_entry].entry);
    } else {
        printf("No entries found!\n");
    }
}

int main() {
    digital_diary_t diary;
    init_diary(&diary);

    char date[] = "2023-02-27";
    char entry[] = "Went to the park and saw a squirrel!";

    add_entry(&diary, date, entry);

    print_entry(&diary);

    return 0;
}