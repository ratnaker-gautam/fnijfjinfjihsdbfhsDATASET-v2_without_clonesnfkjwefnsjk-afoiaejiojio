//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 1024

// Structure to hold diary entries
typedef struct {
    char content[MAX_LENGTH];
    time_t timestamp;
} DiaryEntry;

DiaryEntry diary[MAX_ENTRIES];
int entryCount = 0;

// Function to add an entry to the diary
void addEntry(const char* entryContent) {
    if (entryCount < MAX_ENTRIES) {
        strcpy(diary[entryCount].content, entryContent);
        diary[entryCount].timestamp = time(NULL);
        entryCount++;
        
        printf("A whisper of the cosmos has been recorded...\n");
    } else {
        printf("The diary has become a withering tree, no more entries can be added.\n");
    }
}

// Function to view all diary entries
void viewEntries() {
    if (entryCount == 0) {
        printf("The void beckons... There are no entries to display.\n");
        return;
    }

    printf("The memories of a thousand sunsets dance before your eyes:\n");
    for (int i = 0; i < entryCount; i++) {
        printf("Entry %d: %s\n", i + 1, diary[i].content);
        printf("Timestamp: %s", ctime(&diary[i].timestamp));
    }
}

// Function to find an entry by keyword
void findEntry(const char* keyword) {
    printf("Searching for the echoes of \"%s\"...\n", keyword);
    int found = 0;

    for (int i = 0; i < entryCount; i++) {
        if (strstr(diary[i].content, keyword) != NULL) {
            printf("Entry %d: %s\n", i + 1, diary[i].content);
            printf("Timestamp: %s", ctime(&diary[i].timestamp));
            found = 1;
        }
    }
    if (!found) {
        printf("The shadows do not whisper that name.\n");
    }
}

void clearEntries() {
    entryCount = 0;
    printf("The diary has been cleansed—like a blank canvas under a crescent moon.\n");
}

int main() {
    char input[MAX_LENGTH];
    int choice;

    printf("Welcome to the Surrealist Digital Diary\n");
    printf("Where thoughts flow like rivers in a dream...\n");

    while (1) {
        printf("\nMenu:\n");
        printf("1. Add Entry\n");
        printf("2. View Entries\n");
        printf("3. Find Entry\n");
        printf("4. Clear Entries\n");
        printf("5. Exit\n");
        printf("Choose your fate (1-5): ");
        
        fgets(input, sizeof(input), stdin);
        choice = atoi(input);

        switch (choice) {
            case 1:
                printf("Pour your thoughts into the abyss (write your entry): ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = 0;  // Remove newline
                addEntry(input);
                break;
            case 2:
                viewEntries();
                break;
            case 3:
                printf("What do you seek in this labyrinth of paper? (enter keyword): ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = 0;  // Remove newline
                findEntry(input);
                break;
            case 4:
                clearEntries();
                break;
            case 5:
                printf("The stars beckon your departure... until next time.\n");
                exit(0);
            default:
                printf("That choice is but a mirage in the desert of time.\n");
                break;
        }
    }
    
    return 0;
}