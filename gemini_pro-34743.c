//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_ENTRIES 100

struct diary_entry {
    time_t timestamp;
    char *text;
};

struct diary {
    struct diary_entry entries[MAX_ENTRIES];
    int num_entries;
};

struct diary *diary_new() {
    struct diary *diary = malloc(sizeof(struct diary));
    if (diary == NULL) {
        return NULL;
    }
    diary->num_entries = 0;
    return diary;
}

void diary_free(struct diary *diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        free(diary->entries[i].text);
    }
    free(diary);
}

int diary_add_entry(struct diary *diary, time_t timestamp, const char *text) {
    if (diary->num_entries >= MAX_ENTRIES) {
        return -1;
    }
    struct diary_entry entry = {timestamp, strdup(text)};
    diary->entries[diary->num_entries++] = entry;
    return 0;
}

void diary_print_entry(const struct diary_entry *entry) {
    char *ctime_str = ctime(&entry->timestamp);
    printf("%s: %s", ctime_str, entry->text);
}

void diary_print_all(const struct diary *diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        diary_print_entry(&diary->entries[i]);
    }
}

int main() {
    struct diary *diary = diary_new();
    if (diary == NULL) {
        return EXIT_FAILURE;
    }

    // Add some sample entries
    diary_add_entry(diary, time(NULL), "I woke up this morning and had a great breakfast.");
    diary_add_entry(diary, time(NULL), "I went for a walk in the park and saw some beautiful flowers.");
    diary_add_entry(diary, time(NULL), "I met a new friend today and we had a great conversation.");

    // Print all entries
    diary_print_all(diary);

    // Free diary
    diary_free(diary);

    return EXIT_SUCCESS;
}