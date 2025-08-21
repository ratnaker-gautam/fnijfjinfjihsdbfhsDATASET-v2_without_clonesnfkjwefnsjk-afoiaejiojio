//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct diary_entry {
    char *title;
    char *content;
    time_t timestamp;
};

struct diary {
    struct diary_entry *entries;
    int num_entries;
    char *name;
};

struct diary *create_diary(char *name) {
    struct diary *diary = malloc(sizeof(struct diary));
    diary->entries = malloc(0);
    diary->num_entries = 0;
    diary->name = name;
    return diary;
}

void add_entry(struct diary *diary, char *title, char *content) {
    diary->entries = realloc(diary->entries, (diary->num_entries + 1) * sizeof(struct diary_entry));
    diary->entries[diary->num_entries].title = title;
    diary->entries[diary->num_entries].content = content;
    diary->entries[diary->num_entries].timestamp = time(NULL);
    diary->num_entries++;
}

void print_diary(struct diary *diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        struct diary_entry *entry = &diary->entries[i];
        printf("Title: %s\n", entry->title);
        printf("Content: %s\n", entry->content);
        printf("Timestamp: %s\n", ctime(&entry->timestamp));
        printf("\n");
    }
}

int main() {
    struct diary *diary = create_diary("My Diary");

    add_entry(diary, "First Entry", "This is my first entry in my digital diary.");
    add_entry(diary, "Second Entry", "This is my second entry in my digital diary.");
    add_entry(diary, "Third Entry", "This is my third entry in my digital diary.");

    print_diary(diary);

    return 0;
}