//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 5000

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} DiaryEntry;

int main() {
    FILE *diary;
    char filename[50] = "diary.txt";
    char entry[MAX_ENTRY_LENGTH];
    char date[20];
    int numEntries = 0;
    DiaryEntry diaryEntries[MAX_ENTRIES];

    diary = fopen(filename, "a");

    if (diary == NULL) {
        printf("Error opening diary file.\n");
        exit(1);
    }

    while (1) {
        printf("\nWelcome to your digital diary!\n");
        printf("What would you like to do?\n");
        printf("1. Write a new entry\n");
        printf("2. Read previous entries\n");
        printf("3. Exit\n");

        fgets(entry, MAX_ENTRY_LENGTH, stdin);
        if (strncmp(entry, "1", 1) == 0) {
            printf("\nEnter the date (YYYY-MM-DD): ");
            fgets(date, 20, stdin);

            strcpy(diaryEntries[numEntries].date, date);
            printf("\nEnter your entry:\n");
            fgets(diaryEntries[numEntries].entry, MAX_ENTRY_LENGTH, stdin);

            fprintf(diary, "%s - %s\n", date, diaryEntries[numEntries].entry);
            numEntries++;

            printf("\nEntry saved successfully!\n");
        } else if (strncmp(entry, "2", 1) == 0) {
            if (numEntries == 0) {
                printf("\nNo entries found.\n");
            } else {
                printf("\nPrevious entries:\n");
                for (int i = 0; i < numEntries; i++) {
                    fprintf(stdout, "%s - %s\n", diaryEntries[i].date, diaryEntries[i].entry);
                }
            }
        } else if (strncmp(entry, "3", 1) == 0) {
            printf("\nExiting program...\n");
            break;
        } else {
            printf("\nInvalid input. Please try again.\n");
        }
    }

    fclose(diary);
    return 0;
}