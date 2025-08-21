//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 100
#define ENTRY_SIZE 200

typedef struct {
    char date[20];
    char entry[ENTRY_SIZE];
} diary_entry_t;

typedef struct {
    diary_entry_t entries[DIARY_SIZE];
    int current_entry;
} diary_t;

void init_diary(diary_t* diary) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        diary->entries[i].date[0] = '\0';
        diary->entries[i].entry[0] = '\0';
    }
    diary->current_entry = 0;
}

void add_entry(diary_t* diary, char* date, char* entry) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        if (diary->entries[i].date[0] == '\0') {
            strcpy(diary->entries[i].date, date);
            strcpy(diary->entries[i].entry, entry);
            diary->current_entry = i;
            return;
        }
    }
    printf("Error: Diary is full. Please delete some entries before adding new ones.\n");
}

void delete_entry(diary_t* diary, int index) {
    if (index < DIARY_SIZE && index >= 0) {
        memset(diary->entries[index].date, 0, sizeof(diary->entries[index].date));
        memset(diary->entries[index].entry, 0, sizeof(diary->entries[index].entry));
        diary->current_entry = index;
    }
}

void view_entry(diary_t* diary, int index) {
    printf("Diary Entry %d:\n", index + 1);
    printf("Date: %s\n", diary->entries[index].date);
    printf("Entry: %s\n", diary->entries[index].entry);
}

int main() {
    diary_t diary;
    init_diary(&diary);

    char date[] = "2023-02-27";
    char entry[] = "Went to the park and saw a squirrel!";

    add_entry(&diary, date, entry);

    view_entry(&diary, 0);

    delete_entry(&diary, 1);

    view_entry(&diary, 0);

    return 0;
}