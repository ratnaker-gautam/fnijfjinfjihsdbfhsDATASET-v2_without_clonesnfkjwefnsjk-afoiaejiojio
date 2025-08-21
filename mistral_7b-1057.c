//MISTRAL-7B DATASET v1.0 Category: Digital Diary ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define ENTRY_SIZE 256

// Ada Lovelace-inspired structure for diary entries
typedef struct {
    char title[128];
    char content[128];
    time_t timestamp;
} LadyAdaEntry;

// Function to print the header of the diary
void printHeader() {
    printf("\n");
    printf("---------------------------------------------------------\n");
    printf("|                   Lady Ada's Digital Diary              |\n");
    printf("|                                                       |\n");
    printf("|     Created with love by [Your Name]                    |\n");
    printf("|                                                       |\n");
    printf("---------------------------------------------------------\n");
}

// Function to add a new entry to the diary
void addEntry(LadyAdaEntry *entries, const char *title, const char *content) {
    time_t currentTime = time(NULL);
    LadyAdaEntry *entry = &entries[findEmptyEntry(entries)];
    strcpy(entry->title, title);
    strcpy(entry->content, content);
    entry->timestamp = currentTime;
}

// Function to display the entries in the diary
void displayEntries(LadyAdaEntry *entries) {
    printHeader();
    for (int i = 0; i < MAX_ENTRIES && entries[i].title[0] != '\0'; ++i) {
        printf("| Entry %d | %s | %s | %s |\n", i + 1, entries[i].title, ctime(&entries[i].timestamp));
        printf("---------------------------------------------------------\n");
    }
}

// Helper function to find the first empty entry in the diary
int findEmptyEntry(LadyAdaEntry *entries) {
    for (int i = 0; i < MAX_ENTRIES; ++i) {
        if (entries[i].title[0] == '\0') {
            return i;
        }
    }
    return -1;
}

int main() {
    LadyAdaEntry entries[MAX_ENTRIES];

    // Initialize the diary with some entries (Ada Lovelace-inspired quotes)
    addEntry(entries, "On Science and Poetry", "Science is a pure note – Mathematics is its fundamental language – and I do not see how the greatest head or the greatest heart can do without it.");
    addEntry(entries, "Analytical Engine", "I have not meant to invent another engine, I have but wanted to make algebraic symbols do the work of calculating engineers, in order that machines might be constructed corresponding with the ideal equality of mathematical beauty.");
    addEntry(entries, "Imagination and Logic", "Imagination is the highest kinetic power. It is the flying out of all bonds."
                                            " Logic, on the contrary, is the highest static power. It is that which gives us the law of gravitation.");

    // Display the contents of the diary
    displayEntries(entries);

    return 0;
}