//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_SIZE 1024

struct DiaryEntry {
    time_t timestamp;
    char *text;
};

struct DigitalDiary {
    struct DiaryEntry entries[MAX_ENTRIES];
    int num_entries;
};

struct DigitalDiary *create_diary() {
    struct DigitalDiary *diary = malloc(sizeof(struct DigitalDiary));
    if (!diary) {
        return NULL;
    }
    diary->num_entries = 0;
    return diary;
}

void free_diary(struct DigitalDiary *diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        free(diary->entries[i].text);
    }
    free(diary);
}

int add_entry(struct DigitalDiary *diary, char *text) {
    if (diary->num_entries == MAX_ENTRIES) {
        return -1;
    }
    struct DiaryEntry *entry = &diary->entries[diary->num_entries++];
    entry->timestamp = time(NULL);
    entry->text = strdup(text);
    return 0;
}

int delete_entry(struct DigitalDiary *diary, int index) {
    if (index < 0 || index >= diary->num_entries) {
        return -1;
    }
    for (int i = index + 1; i < diary->num_entries; i++) {
        diary->entries[i - 1] = diary->entries[i];
    }
    diary->num_entries--;
    return 0;
}

void print_diary(struct DigitalDiary *diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        struct DiaryEntry *entry = &diary->entries[i];
        printf("Entry %d:\n", i + 1);
        printf("Timestamp: %s\n", ctime(&entry->timestamp));
        printf("Text: %s\n\n", entry->text);
    }
}

int main() {
    struct DigitalDiary *diary = create_diary();
    if (!diary) {
        fprintf(stderr, "Error: Could not create diary\n");
        return 1;
    }

    add_entry(diary, "This is my first entry.");
    add_entry(diary, "I am learning how to use this digital diary.");
    add_entry(diary, "I think this is a great way to keep track of my thoughts and experiences.");

    print_diary(diary);

    delete_entry(diary, 1);

    print_diary(diary);

    free_diary(diary);

    return 0;
}