//MISTRAL-7B DATASET v1.0 Category: Digital Diary ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DIARY_SIZE 10
#define ENTRY_SIZE 100

typedef struct DiaryEntry {
    char title[50];
    char content[ENTRY_SIZE];
    int index;
} DiaryEntry;

DiaryEntry diary[DIARY_SIZE];
int currentEntry = -1;

void initDiary() {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        diary[i].index = i;
        strcpy(diary[i].title, "Untitled");
        diary[i].content[0] = '\0';
    }
}

int isDiaryFull() {
    return (currentEntry + 1) % DIARY_SIZE == 0;
}

int addEntry(const char* title, const char* content) {
    if (isDiaryFull()) {
        puts("Error: Diary is full.");
        return -1;
    }

    strcpy(diary[currentEntry + 1].title, title);
    strcpy(diary[currentEntry + 1].content, content);
    currentEntry++;

    puts("Entry added successfully.");
    return 0;
}

void displayEntries() {
    int i;

    puts("\n===== Your Digital Diary =====\n");
    for (i = 0; i <= currentEntry; i++) {
        printf("Entry %d:\nTitle: %s\nContent:\n%s\n", diary[i].index, diary[i].title, diary[i].content);
    }
}

void deleteEntry(int index) {
    if (index < 0 || index > currentEntry) {
        puts("Error: Invalid entry index.");
        return;
    }

    strcpy(diary[index].title, "Deleted");
    strcpy(diary[index].content, "");

    memmove(&diary[index], &diary[index + 1], (currentEntry - index) * sizeof(DiaryEntry));
    currentEntry--;

    puts("Entry deleted successfully.");
}

int main() {
    int choice, titleLength, contentLength;
    char title[50], content[ENTRY_SIZE];

    initDiary();

    while (1) {
        puts("\n===== Your Digital Diary =====\n");
        puts("1. Add Entry\n2. Display Entries\n3. Delete Entry\n4. Exit");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter title length: ");
                scanf("%d", &titleLength);
                printf("Enter title: ");
                scanf("%s", title);
                printf("Enter content length: ");
                scanf("%d", &contentLength);
                printf("Enter content: ");
                scanf("%[^\n]s", content);
                addEntry(title, content);
                break;
            case 2:
                displayEntries();
                break;
            case 3:
                printf("Enter entry index to delete: ");
                scanf("%d", &choice);
                deleteEntry(choice);
                break;
            case 4:
                exit(0);
            default:
                puts("Invalid choice.");
        }
    }

    return 0;
}