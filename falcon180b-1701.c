//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 5000

typedef struct {
    time_t timestamp;
    char content[MAX_ENTRY_LENGTH];
} DiaryEntry;

DiaryEntry entries[MAX_ENTRIES];
int numEntries = 0;

void addEntry() {
    if (numEntries >= MAX_ENTRIES) {
        printf("Diary is full. Cannot add more entries.\n");
        return;
    }

    time_t now = time(NULL);
    DiaryEntry entry = {now, ""};
    entries[numEntries++] = entry;

    printf("New entry added at %s\n", ctime(&now));
}

void editEntry(int index) {
    if (index < 0 || index >= numEntries) {
        printf("Invalid entry index.\n");
        return;
    }

    printf("Entry %d:\n%s", index + 1, entries[index].content);
    printf("Enter new content: ");
    fgets(entries[index].content, MAX_ENTRY_LENGTH, stdin);
    entries[index].content[strcspn(entries[index].content, "\n")] = '\0';
}

void viewEntries() {
    for (int i = 0; i < numEntries; i++) {
        printf("Entry %d:\n%s\n\n", i + 1, entries[i].content);
    }
}

void deleteEntry(int index) {
    if (index < 0 || index >= numEntries) {
        printf("Invalid entry index.\n");
        return;
    }

    numEntries--;
    for (int i = index; i < numEntries; i++) {
        entries[i] = entries[i + 1];
    }
}

int main() {
    srand(time(NULL));

    addEntry();
    addEntry();
    editEntry(0);
    viewEntries();
    deleteEntry(1);
    viewEntries();

    return 0;
}