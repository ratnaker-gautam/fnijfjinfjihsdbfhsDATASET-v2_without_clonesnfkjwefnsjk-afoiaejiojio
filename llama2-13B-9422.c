//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_MAX_ENTRIES 100
#define ENTRY_LENGTH 256

typedef struct {
    char date[16];
    char entry[ENTRY_LENGTH];
} diary_entry_t;

typedef struct {
    diary_entry_t entries[DIARY_MAX_ENTRIES];
    int count;
} diary_t;

diary_t *create_diary(void);
void add_entry(diary_t *diary, char *date, char *entry);
void print_entries(diary_t *diary);

int main(void) {
    diary_t *diary = create_diary();

    // Add some entries
    add_entry(diary, "2022-01-01", "Started a new project");
    add_entry(diary, "2022-01-02", "Worked on project all day");
    add_entry(diary, "2022-01-03", "Went for a walk in the park");

    // Print the entries
    print_entries(diary);

    return 0;
}

diary_t *create_diary(void) {
    diary_t *diary = (diary_t *)calloc(1, sizeof(diary_t));
    diary->count = 0;
    return diary;
}

void add_entry(diary_t *diary, char *date, char *entry) {
    diary_entry_t *new_entry = (diary_entry_t *)calloc(1, sizeof(diary_entry_t));
    strcpy(new_entry->date, date);
    strcpy(new_entry->entry, entry);
    diary->entries[diary->count] = *new_entry;
    diary->count++;
}

void print_entries(diary_t *diary) {
    for (int i = 0; i < diary->count; i++) {
        printf("%s - %s\n", diary->entries[i].date, diary->entries[i].entry);
    }
}