//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct DiaryEntry {
    char *title;
    char *content;
    time_t timestamp;
};

struct DigitalDiary {
    char *name;
    int num_entries;
    struct DiaryEntry **entries;
};

struct DigitalDiary *create_diary(char *name) {
    struct DigitalDiary *diary = malloc(sizeof(struct DigitalDiary));
    if (diary == NULL) {
        return NULL;
    }
    diary->name = strdup(name);
    if (diary->name == NULL) {
        free(diary);
        return NULL;
    }
    diary->num_entries = 0;
    diary->entries = NULL;
    return diary;
}

void destroy_diary(struct DigitalDiary *diary) {
    if (diary == NULL) {
        return;
    }
    for (int i = 0; i < diary->num_entries; i++) {
        free(diary->entries[i]->title);
        free(diary->entries[i]->content);
        free(diary->entries[i]);
    }
    free(diary->entries);
    free(diary->name);
    free(diary);
}

int add_entry(struct DigitalDiary *diary, char *title, char *content) {
    if (diary == NULL || title == NULL || content == NULL) {
        return -1;
    }
    struct DiaryEntry *entry = malloc(sizeof(struct DiaryEntry));
    if (entry == NULL) {
        return -1;
    }
    entry->title = strdup(title);
    if (entry->title == NULL) {
        free(entry);
        return -1;
    }
    entry->content = strdup(content);
    if (entry->content == NULL) {
        free(entry->title);
        free(entry);
        return -1;
    }
    entry->timestamp = time(NULL);

    diary->entries = realloc(diary->entries, (diary->num_entries + 1) * sizeof(struct DiaryEntry *));
    if (diary->entries == NULL) {
        free(entry->title);
        free(entry->content);
        free(entry);
        return -1;
    }
    diary->entries[diary->num_entries] = entry;
    diary->num_entries++;
    return 0;
}

int main() {
    struct DigitalDiary *diary = create_diary("My Diary");
    if (diary == NULL) {
        return 1;
    }

    int result = add_entry(diary, "Today's Entry", "I had a great day today. I went for a walk in the park, and then I met some friends for lunch. In the afternoon, I worked on my new project, and I made a lot of progress. I'm feeling really happy and fulfilled.");
    if (result != 0) {
        destroy_diary(diary);
        return 1;
    }

    for (int i = 0; i < diary->num_entries; i++) {
        printf("%s (%s)\n", diary->entries[i]->title, ctime(&diary->entries[i]->timestamp));
    }

    destroy_diary(diary);
    return 0;
}