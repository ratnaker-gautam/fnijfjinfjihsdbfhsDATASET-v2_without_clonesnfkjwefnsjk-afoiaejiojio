//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LEN 1024

struct entry {
    char *text;
    time_t timestamp;
};

struct diary {
    struct entry entries[MAX_ENTRIES];
    int num_entries;
};

// Create a new diary
struct diary *create_diary() {
    struct diary *diary = malloc(sizeof(struct diary));
    if (diary == NULL) {
        perror("malloc");
        exit(1);
    }

    diary->num_entries = 0;

    return diary;
}

// Add an entry to the diary
void add_entry(struct diary *diary, char *text) {
    if (diary->num_entries >= MAX_ENTRIES) {
        fprintf(stderr, "Error: diary is full\n");
        exit(1);
    }

    struct entry *entry = &diary->entries[diary->num_entries];
    entry->text = strdup(text);
    entry->timestamp = time(NULL);

    diary->num_entries++;
}

// Print the diary
void print_diary(struct diary *diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        struct entry *entry = &diary->entries[i];
        printf("%s", entry->text);
        printf("%s", ctime(&entry->timestamp));
    }
}

// Free the memory allocated by the diary
void free_diary(struct diary *diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        struct entry *entry = &diary->entries[i];
        free(entry->text);
    }

    free(diary);
}

int main() {
    struct diary *diary = create_diary();

    add_entry(diary, "Dear diary,\n\nToday was a great day! I woke up feeling refreshed and energized. I went for a run in the park and then had a delicious breakfast.");
    add_entry(diary, "Dear diary,\n\nToday was a tough day. I had a lot of work to do and I didn't get much sleep last night. I'm feeling overwhelmed and stressed.");
    add_entry(diary, "Dear diary,\n\nToday was a good day. I finished all of my work and I had a great time with my friends.");

    print_diary(diary);
    free_diary(diary);

    return 0;
}