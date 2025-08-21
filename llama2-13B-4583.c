//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 1000
#define DAY_SIZE 32

typedef struct {
    char day[DAY_SIZE];
    char entry[100];
} diary_entry_t;

typedef struct {
    diary_entry_t entries[DIARY_SIZE];
    int current_day;
} digital_diary_t;

void init_diary(digital_diary_t *diary) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        diary->entries[i].day[0] = '\0';
        diary->entries[i].entry[0] = '\0';
    }
    diary->current_day = 0;
}

void add_entry(digital_diary_t *diary, char *day, char *entry) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        if (diary->entries[i].day[0] == '\0') {
            strcpy(diary->entries[i].day, day);
            strcpy(diary->entries[i].entry, entry);
            break;
        }
    }
    if (i == DIARY_SIZE) {
        printf("Error: Diary is full, cannot add new entry\n");
    }
}

void display_diary(digital_diary_t *diary) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        printf("%d: %s - %s\n", i + 1, diary->entries[i].day, diary->entries[i].entry);
    }
}

int main() {
    digital_diary_t diary;
    init_diary(&diary);

    // Add some entries
    add_entry(&diary, "Monday", "Woke up early and went for a run.");
    add_entry(&diary, "Tuesday", "Had a productive day at work.");
    add_entry(&diary, "Wednesday", "Went to the gym after work.");

    // Display the diary
    display_diary(&diary);

    return 0;
}