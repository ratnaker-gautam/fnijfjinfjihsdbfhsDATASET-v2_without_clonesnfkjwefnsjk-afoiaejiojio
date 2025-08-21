//MISTRAL-7B DATASET v1.0 Category: Digital Diary ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define DIARY_SIZE 100
#define ENTRY_SIZE 256

typedef struct DiaryEntry {
    char title[ENTRY_SIZE / 2];
    char content[ENTRY_SIZE - (ENTRY_SIZE / 2)];
} DiaryEntry;

typedef struct Diary {
    DiaryEntry entries[DIARY_SIZE];
    int count;
} Diary;

void binaryEncodeTitle(const char *title, char *binaryTitle) {
    int i;
    for (i = 0; i < strlen(title) && i < ENTRY_SIZE * 3 / 4; i++) {
        binaryTitle[i] = title[i] < 'A' ? '0' + title[i] : '1' + title[i] - 'A';
    }
    binaryTitle[i] = '\0';
}

void binaryEncodeContent(const char *content, char *binaryContent) {
    int i;
    for (i = 0; i < strlen(content) && i < ENTRY_SIZE * 3 / 4; i++) {
        binaryContent[i] =
            isspace(content[i]) ? '0' : isalpha(content[i]) ? '1' + content[i] - 'A' : content[i];
    }
    binaryContent[i] = '\0';
}

int binaryCompare(const char *binaryTitle1, const char *binaryTitle2) {
    int i;
    for (i = 0; binaryTitle1[i] || binaryTitle2[i]; i++) {
        if (binaryTitle1[i] != binaryTitle2[i]) {
            return binaryTitle1[i] - binaryTitle2[i];
        }
    }
    return 0;
}

void addEntry(Diary *diary, const char *title, const char *content) {
    DiaryEntry *entry;
    if (diary->count == DIARY_SIZE) {
        fprintf(stderr, "Diary is full.\n");
        return;
    }
    entry = &diary->entries[diary->count];
    binaryEncodeTitle(title, entry->title);
    binaryEncodeContent(content, entry->content);
    diary->count++;
}

void findEntry(Diary *diary, const char *title) {
    DiaryEntry *entry;
    int i;
    for (i = 0; i < diary->count; i++) {
        entry = &diary->entries[i];
        if (binaryCompare(entry->title, title) == 0) {
            printf("Title: %s\nContent:\n%s\n", entry->title, entry->content);
            return;
        }
    }
    fprintf(stderr, "Entry not found.\n");
}

int main() {
    Diary diary;
    diary.count = 0;

    addEntry(&diary, "First Entry", "Hello World!");
    addEntry(&diary, "Second Entry", "Claude Shannon Style!");
    addEntry(&diary, "Third Entry", "A Digital Diary!");

    findEntry(&diary, "Second Entry");

    return 0;
}