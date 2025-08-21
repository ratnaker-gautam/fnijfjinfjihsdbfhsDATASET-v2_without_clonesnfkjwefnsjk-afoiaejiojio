//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char *title;
    char *content;
    time_t timestamp;
} DiaryEntry;

static DiaryEntry *entries = NULL;
static int num_entries = 0;

void add_entry(const char *title, const char *content) {
    DiaryEntry *entry = malloc(sizeof(DiaryEntry));
    if (!entry) {
        fprintf(stderr, "Failed to allocate memory for new diary entry.\n");
        return;
    }

    entry->id = num_entries++;
    entry->title = strdup(title);
    if (!entry->title) {
        fprintf(stderr, "Failed to allocate memory for entry title.\n");
        free(entry);
        return;
    }

    entry->content = strdup(content);
    if (!entry->content) {
        fprintf(stderr, "Failed to allocate memory for entry content.\n");
        free(entry->title);
        free(entry);
        return;
    }

    entry->timestamp = time(NULL);

    entries = realloc(entries, num_entries * sizeof(DiaryEntry));
    if (!entries) {
        fprintf(stderr, "Failed to reallocate memory for diary entries.\n");
        free(entry->title);
        free(entry->content);
        free(entry);
        return;
    }

    entries[num_entries - 1] = *entry;
}

void list_entries() {
    for (int i = 0; i < num_entries; i++) {
        printf("Entry %d:\n", entries[i].id);
        printf("Title: %s\n", entries[i].title);
        printf("Content: %s\n", entries[i].content);
        printf("Timestamp: %s", ctime(&entries[i].timestamp));
        printf("\n");
    }
}

void free_entries() {
    for (int i = 0; i < num_entries; i++) {
        free(entries[i].title);
        free(entries[i].content);
    }

    free(entries);
}

int main() {
    add_entry("My First Entry", "This is my first entry in my digital diary.");
    add_entry("My Second Entry", "This is my second entry in my digital diary.");
    add_entry("My Third Entry", "This is my third entry in my digital diary.");

    list_entries();

    free_entries();

    return 0;
}