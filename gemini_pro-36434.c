//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LEN 1024

// A digital diary entry
struct entry {
    time_t timestamp;
    char text[MAX_ENTRY_LEN];
};

// The digital diary
struct diary {
    struct entry entries[MAX_ENTRIES];
    int num_entries;
};

// Create a new diary
struct diary *diary_new() {
    struct diary *diary = malloc(sizeof(struct diary));
    if (diary == NULL) {
        return NULL;
    }

    diary->num_entries = 0;
    return diary;
}

// Add an entry to the diary
int diary_add_entry(struct diary *diary, const char *text) {
    if (diary->num_entries >= MAX_ENTRIES) {
        return -1;
    }

    struct entry *entry = &diary->entries[diary->num_entries++];
    entry->timestamp = time(NULL);
    strcpy(entry->text, text);
    return 0;
}

// Print the diary
void diary_print(struct diary *diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        struct entry *entry = &diary->entries[i];
        printf("%s", ctime(&entry->timestamp));
        printf("%s\n", entry->text);
    }
}

// Free the diary
void diary_free(struct diary *diary) {
    free(diary);
}

int main() {
    struct diary *diary = diary_new();
    if (diary == NULL) {
        return -1;
    }

    // Add some entries to the diary
    diary_add_entry(diary, "This is my first diary entry.");
    diary_add_entry(diary, "I'm feeling really happy today.");
    diary_add_entry(diary, "I'm going to go for a walk in the park.");

    // Print the diary
    diary_print(diary);

    // Free the diary
    diary_free(diary);

    return 0;
}