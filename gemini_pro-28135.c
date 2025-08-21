//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LEN 100

typedef struct {
    char title[MAX_ENTRY_LEN];
    char body[MAX_ENTRY_LEN];
    int date;  // YYYYMMDD
} DiaryEntry;

DiaryEntry entries[MAX_ENTRIES];
int numEntries = 0;

void addEntry(char *title, char *body, int date) {
    if (numEntries >= MAX_ENTRIES) {
        printf("Sorry, your diary is full!\n");
        return;
    }

    strcpy(entries[numEntries].title, title);
    strcpy(entries[numEntries].body, body);
    entries[numEntries].date = date;
    numEntries++;
}

void printEntry(DiaryEntry entry) {
    printf("Title: %s\n", entry.title);
    printf("Body: %s\n", entry.body);
    printf("Date: %d\n", entry.date);
}

void printAllEntries() {
    for (int i = 0; i < numEntries; i++) {
        printEntry(entries[i]);
        printf("\n");
    }
}

int main() {
    // Add some sample entries to the diary
    addEntry("My First Entry", "This is my first entry in my digital diary!", 20230308);
    addEntry("A Day at the Park", "I went to the park today and it was beautiful!", 20230309);
    addEntry("A Trip to the Beach", "I went to the beach with my friends today and we had a blast!", 20230310);

    // Print all the entries in the diary
    printAllEntries();

    return 0;
}