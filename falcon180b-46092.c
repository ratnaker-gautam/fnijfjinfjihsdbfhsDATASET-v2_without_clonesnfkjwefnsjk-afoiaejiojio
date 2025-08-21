//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 5000
#define MAX_TAGS 10

typedef struct {
    char date[20];
    char time[20];
    char entry[MAX_ENTRY_LENGTH];
    char tags[MAX_TAGS][20];
    int tagCount;
} Entry;

Entry entries[MAX_ENTRIES];
int numEntries = 0;

void addEntry() {
    printf("Enter date (YYYY-MM-DD): ");
    scanf("%s", entries[numEntries].date);

    printf("Enter time (HH:MM:SS): ");
    scanf("%s", entries[numEntries].time);

    printf("Enter entry: ");
    scanf("%[^\n]", entries[numEntries].entry);

    int j = 0;
    char tag[20];
    while (j < MAX_TAGS && scanf(" %s", tag)!= EOF) {
        strcpy(entries[numEntries].tags[j], tag);
        j++;
    }
    entries[numEntries].tagCount = j;

    numEntries++;
}

void viewEntries() {
    for (int i = 0; i < numEntries; i++) {
        printf("%s %s %s\n", entries[i].date, entries[i].time, entries[i].entry);
        for (int j = 0; j < entries[i].tagCount; j++) {
            printf("\t%s\n", entries[i].tags[j]);
        }
        printf("\n");
    }
}

void searchEntries(char *keyword) {
    for (int i = 0; i < numEntries; i++) {
        if (strstr(entries[i].entry, keyword)!= NULL || strstr(entries[i].tags[0], keyword)!= NULL) {
            printf("%s %s %s\n", entries[i].date, entries[i].time, entries[i].entry);
            for (int j = 0; j < entries[i].tagCount; j++) {
                printf("\t%s\n", entries[i].tags[j]);
            }
            printf("\n");
        }
    }
}

int main() {
    srand(time(NULL));

    printf("Welcome to your digital diary!\n");

    while (1) {
        printf("\nWhat would you like to do?\n");
        printf("1. Add an entry\n");
        printf("2. View entries\n");
        printf("3. Search entries\n");
        printf("4. Exit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addEntry();
                break;
            case 2:
                viewEntries();
                break;
            case 3:
                char keyword[100];
                printf("Enter keyword: ");
                scanf("%s", keyword);
                searchEntries(keyword);
                break;
            case 4:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}