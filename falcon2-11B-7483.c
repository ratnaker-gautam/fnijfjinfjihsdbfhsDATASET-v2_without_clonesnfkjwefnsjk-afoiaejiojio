//Falcon2-11B DATASET v1.0 Category: Digital Diary ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to create a new diary entry
void createDiaryEntry(char* entry) {
    // Print the entry to the console
    printf("%s\n", entry);

    // Store the entry in the diary file
    FILE* diaryFile = fopen("diary.txt", "a");
    if (diaryFile == NULL) {
        printf("Error opening diary file!\n");
        exit(1);
    }

    fprintf(diaryFile, "%s\n", entry);
    fclose(diaryFile);
}

// Function to read the diary entries
void readDiaryEntries() {
    // Open the diary file
    FILE* diaryFile = fopen("diary.txt", "r");
    if (diaryFile == NULL) {
        printf("Error opening diary file!\n");
        exit(1);
    }

    // Read the entries from the diary file
    char entry[100];
    while (fgets(entry, sizeof(entry), diaryFile)!= NULL) {
        printf("%s\n", entry);
    }

    // Close the diary file
    fclose(diaryFile);
}

int main() {
    char entry[100];
    srand(time(NULL));

    // Prompt the user for an entry
    printf("Enter your diary entry: ");
    fgets(entry, sizeof(entry), stdin);

    // Create a new diary entry
    createDiaryEntry(entry);

    // Read the diary entries
    readDiaryEntries();

    return 0;
}