//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 1000

typedef struct {
    time_t timestamp;
    char entry[1000];
} Entry;

Entry* entries = NULL;
int entryCount = 0;

void addEntry(char* newEntry) {
    Entry* newEntryStruct = (Entry*) malloc(sizeof(Entry));
    strcpy(newEntryStruct->entry, newEntry);
    newEntryStruct->timestamp = time(NULL);
    entries = realloc(entries, sizeof(Entry) * ++entryCount);
    entries[entryCount - 1] = *newEntryStruct;
    free(newEntryStruct);
}

void viewEntries() {
    for (int i = 0; i < entryCount; i++) {
        printf("%s\n", entries[i].entry);
    }
}

int main() {
    setbuf(stdout, NULL);

    char input[1000];
    while (1) {
        printf("Digital Diary - ");
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "addEntry") == 0) {
            char newEntry[1000];
            printf("Enter new entry: ");
            fgets(newEntry, sizeof(newEntry), stdin);
            addEntry(newEntry);
        } else if (strcmp(input, "viewEntries") == 0) {
            viewEntries();
        } else if (strcmp(input, "exit") == 0) {
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}