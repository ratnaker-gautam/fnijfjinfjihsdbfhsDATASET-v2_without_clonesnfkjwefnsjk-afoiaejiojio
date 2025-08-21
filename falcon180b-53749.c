//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} DiaryEntry;

DiaryEntry entries[MAX_ENTRIES];
int numEntries = 0;

void addEntry(char* date, char* entry) {
    strncpy(entries[numEntries].date, date, 19);
    strncpy(entries[numEntries].entry, entry, MAX_ENTRY_LENGTH - 1);
    numEntries++;
}

void printEntries() {
    for (int i = 0; i < numEntries; i++) {
        printf("%s: %s\n", entries[i].date, entries[i].entry);
    }
}

int main() {
    srand(time(NULL));

    char* verbs[] = {"wrote", "typed", "scribbled", "jotted down", "recorded"};
    char* adjectives[] = {"interesting", "boring", "exciting", "mundane", "thought-provoking"};

    int numVerbs = sizeof(verbs) / sizeof(verbs[0]);
    int numAdjectives = sizeof(adjectives) / sizeof(adjectives[0]);

    char date[20];
    sprintf(date, "%04d-%02d-%02d", rand() % 10000 + 1900, rand() % 13 + 1, rand() % 32 + 1);

    addEntry(date, "Dear Diary,");
    addEntry(date, "Today was a very ");
    addEntry(date, verbs[rand() % numVerbs]);
    addEntry(date, " day. I ");
    addEntry(date, verbs[rand() % numVerbs]);
    addEntry(date, " about ");
    addEntry(date, adjectives[rand() % numAdjectives]);
    addEntry(date, " things that happened.");
    addEntry(date, "Love,");
    addEntry(date, "Alan");

    printEntries();

    return 0;
}