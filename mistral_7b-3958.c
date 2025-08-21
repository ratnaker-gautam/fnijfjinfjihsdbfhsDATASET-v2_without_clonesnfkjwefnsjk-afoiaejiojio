//MISTRAL-7B DATASET v1.0 Category: Digital Diary ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 30

typedef struct DiaryEntry {
    char title[51];
    char body[256];
    char date[11];
} DiaryEntry;

DiaryEntry diary[DIARY_SIZE];

void addEntry(DiaryEntry *entry) {
    strcpy(entry->title, "Untitled");
    strcpy(entry->body, "");

    time_t now = time(NULL);
    struct tm *local = localtime(&now);

    strftime(entry->date, sizeof(entry->date), "%Y-%m-%d", local);
}

void displayDiary(const DiaryEntry *diary, int size) {
    for (int i = 0; i < size; i++) {
        printf("%s | %s\n", diary[i].date, diary[i].title);
        printf("%s\n", diary[i].body);
        printf("----------------------------\n");
    }
}

int main() {
    for (int i = 0; i < DIARY_SIZE; i++) {
        addEntry(&diary[i]);
    }

    for (int i = 0; i < 5; i++) {
        DiaryEntry *entry = &diary[i];
        printf("Enter title for entry %d: ", i + 1);
        scanf("%50s", entry->title);

        printf("Enter body for entry %d: ", i + 1);
        fgets(entry->body, sizeof(entry->body), stdin);
        entry->body[strcspn(entry->body, "\n")] = '\0';
    }

    displayDiary(diary, DIARY_SIZE);

    return 0;
}