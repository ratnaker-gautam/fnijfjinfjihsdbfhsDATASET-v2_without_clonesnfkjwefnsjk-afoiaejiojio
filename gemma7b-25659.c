//Gemma-7B DATASET v1.0 Category: Digital Diary ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10

typedef struct Entry {
    char **words;
    int wordCount;
    struct Entry *next;
} Entry;

Entry *head = NULL;

void addWord(char *word) {
    Entry *newEntry = malloc(sizeof(Entry));
    newEntry->words = malloc(MAX_WORDS * sizeof(char *));
    newEntry->wordCount = 0;

    if (head == NULL) {
        head = newEntry;
    } else {
        head->next = newEntry;
        head = newEntry;
    }

    newEntry->words[newEntry->wordCount++] = word;
}

void displayEntries() {
    Entry *currentEntry = head;
    while (currentEntry) {
        printf("Entry:\n");
        for (int i = 0; i < currentEntry->wordCount; i++) {
            printf("  - %s\n", currentEntry->words[i]);
        }
        printf("\n");
        currentEntry = currentEntry->next;
    }
}

int main() {
    addWord("Hello");
    addWord("World");
    addWord("!");
    addWord("This");
    addWord("is");
    addWord("a");
    addWord("digital");
    addWord("diary.");

    displayEntries();

    return 0;
}