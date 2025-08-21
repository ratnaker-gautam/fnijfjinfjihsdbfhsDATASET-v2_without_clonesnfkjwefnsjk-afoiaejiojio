//Code Llama-13B DATASET v1.0 Category: Digital Diary ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Struct for storing diary entry
struct DiaryEntry {
    char date[11];
    char time[9];
    char entry[256];
};

// Function for writing a diary entry
void writeDiaryEntry(struct DiaryEntry entry) {
    FILE *fp = fopen("diary.txt", "a");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return;
    }
    fprintf(fp, "%s %s %s\n", entry.date, entry.time, entry.entry);
    fclose(fp);
}

// Function for reading a diary entry
struct DiaryEntry readDiaryEntry(int index) {
    struct DiaryEntry entry;
    FILE *fp = fopen("diary.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return entry;
    }
    char line[256];
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (index == 0) {
            strcpy(entry.date, line);
        } else if (index == 1) {
            strcpy(entry.time, line);
        } else if (index == 2) {
            strcpy(entry.entry, line);
        }
        index++;
    }
    fclose(fp);
    return entry;
}

// Main function
int main() {
    // Write a diary entry
    struct DiaryEntry entry;
    strcpy(entry.date, "2023-02-01");
    strcpy(entry.time, "12:00:00");
    strcpy(entry.entry, "This is a test entry.");
    writeDiaryEntry(entry);

    // Read a diary entry
    struct DiaryEntry readEntry = readDiaryEntry(0);
    printf("Date: %s\n", readEntry.date);
    printf("Time: %s\n", readEntry.time);
    printf("Entry: %s\n", readEntry.entry);

    return 0;
}