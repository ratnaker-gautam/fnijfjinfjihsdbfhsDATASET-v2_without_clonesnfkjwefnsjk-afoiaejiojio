//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: Linus Torvalds
// Linus Torvalds style digital diary

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Entry structure
typedef struct entry {
    time_t timestamp;
    char *text;
} entry_t;

// Diary structure
typedef struct diary {
    int num_entries;
    entry_t *entries;
} diary_t;

// Create a new diary
diary_t *diary_new() {
    diary_t *diary = malloc(sizeof(diary_t));
    if (diary == NULL) {
        return NULL;
    }
    diary->num_entries = 0;
    diary->entries = NULL;
    return diary;
}

// Add an entry to a diary
int diary_add_entry(diary_t *diary, const char *text) {
    if (diary == NULL || text == NULL) {
        return -1;
    }
    entry_t *entry = malloc(sizeof(entry_t));
    if (entry == NULL) {
        return -1;
    }
    entry->timestamp = time(NULL);
    entry->text = strdup(text);
    diary->entries = realloc(diary->entries, (diary->num_entries + 1) * sizeof(entry_t));
    if (diary->entries == NULL) {
        free(entry);
        return -1;
    }
    diary->entries[diary->num_entries++] = *entry;
    return 0;
}

// Free a diary
void diary_free(diary_t *diary) {
    if (diary == NULL) {
        return;
    }
    for (int i = 0; i < diary->num_entries; i++) {
        free(diary->entries[i].text);
    }
    free(diary->entries);
    free(diary);
}

// Print a diary
void diary_print(diary_t *diary) {
    if (diary == NULL) {
        return;
    }
    for (int i = 0; i < diary->num_entries; i++) {
        printf("%s\n", diary->entries[i].text);
    }
}

// Main function
int main()
{
    // Create a new diary
    diary_t *diary = diary_new();

    // Add entries
    time_t t=time(NULL);
    diary_add_entry(diary, "Started working on a new project today.");
    diary_add_entry(diary, "Made some good progress on the project.");
    diary_add_entry(diary, "The project is getting more exciting!");

    // Print the diary
    printf("Here is my digital diary for %s:\n", asctime(localtime(&t)));
    diary_print(diary);

    // Free the diary
    diary_free(diary);

    return 0;
}