//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct DiaryEntry {
    char date[11];
    char time[9];
    char title[51];
    char body[1001];
};

struct Diary {
    struct DiaryEntry entries[100];
    int num_entries;
};

void add_entry(struct Diary *diary, struct DiaryEntry entry) {
    if (diary->num_entries >= 100) {
        printf("Diary is full!\n");
        return;
    }

    diary->entries[diary->num_entries] = entry;
    diary->num_entries++;
}

void print_entry(struct DiaryEntry entry) {
    printf("Date: %s\n", entry.date);
    printf("Time: %s\n", entry.time);
    printf("Title: %s\n", entry.title);
    printf("Body: %s\n\n", entry.body);
}

void print_diary(struct Diary diary) {
    for (int i = 0; i < diary.num_entries; i++) {
        print_entry(diary.entries[i]);
    }
}

int main() {
    struct Diary diary;
    diary.num_entries = 0;

    // Add some entries to the diary
    struct DiaryEntry entry1 = {"2023-01-01", "09:00", "New Year's Day", "Happy New Year!"};
    add_entry(&diary, entry1);

    struct DiaryEntry entry2 = {"2023-01-02", "10:00", "New Goals", "I'm going to lose weight and get in shape this year!"};
    add_entry(&diary, entry2);

    struct DiaryEntry entry3 = {"2023-01-03", "11:00", "First Workout", "I went for a run and did some push-ups."};
    add_entry(&diary, entry3);

    // Print the diary
    print_diary(diary);

    return 0;
}