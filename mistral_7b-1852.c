//MISTRAL-7B DATASET v1.0 Category: Digital Diary ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Struct for diary entry
typedef struct {
    time_t time;
    char title[100];
    char content[500];
} DiaryEntry;

// Function to generate random diary entries
void generateRandomEntry(DiaryEntry *entry) {
    time_t now = time(NULL);
    entry->time = now;
    strcpy(entry->title, "Mysterious Event");
    strcpy(entry->content, "An enigmatic figure was seen lurking in the shadows. Could it be a ghost or a thief? Only time will tell...");
}

// Function to save diary entry to file
void saveEntryToFile(const char *filename, DiaryEntry entry) {
    FILE *file = fopen(filename, "a");
    if (file == NULL) {
        printf("Error: Could not open file %s for writing.\n", filename);
        return;
    }

    // Write entry to file
    fprintf(file, "%s: %s\n", ctime(&entry.time), entry.title);
    fprintf(file, "%s\n", entry.content);
    fclose(file);

    printf("Diary entry saved successfully!\n");
}

int main() {
    DiaryEntry myEntry;

    // Generate random entry
    generateRandomEntry(&myEntry);

    // Save entry to file
    saveEntryToFile("digital_diary.txt", myEntry);

    // Print diary entry to console
    printf("\nTitle: %s\n", myEntry.title);
    printf("Content:\n%s\n", myEntry.content);
    printf("Time: %s", ctime(&myEntry.time));

    return 0;
}