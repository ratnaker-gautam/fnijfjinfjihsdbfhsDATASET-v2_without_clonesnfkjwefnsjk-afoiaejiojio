//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry diary[MAX_ENTRIES];
int numEntries = 0;

void addEntry(char* date, char* entry) {
    strncpy(diary[numEntries].date, date, 20);
    strncpy(diary[numEntries].entry, entry, MAX_ENTRY_LENGTH);
    numEntries++;
}

void printEntries() {
    for(int i = 0; i < numEntries; i++) {
        printf("%s - %s\n", diary[i].date, diary[i].entry);
    }
}

void addEntryMenu() {
    char date[20];
    char entry[1000];
    printf("Enter the date (YYYY-MM-DD): ");
    scanf("%s", date);
    printf("Enter your entry: ");
    fgets(entry, 1000, stdin);
    entry[strcspn(entry, "\n")] = '\0';
    addEntry(date, entry);
    printf("Entry added!\n");
}

void viewEntriesMenu() {
    printf("Your entries:\n");
    printEntries();
}

void deleteEntryMenu() {
    int choice;
    printf("Enter the number of the entry you want to delete: ");
    scanf("%d", &choice);
    if(choice >= 0 && choice < numEntries) {
        numEntries--;
        for(int i = choice; i < numEntries; i++) {
            strcpy(diary[i].date, diary[i+1].date);
            strcpy(diary[i].entry, diary[i+1].entry);
        }
    } else {
        printf("Invalid choice.\n");
    }
}

int main() {
    char choice;
    do {
        printf("Digital Diary\n");
        printf("1. Add entry\n");
        printf("2. View entries\n");
        printf("3. Delete entry\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);
        switch(choice) {
            case '1':
                addEntryMenu();
                break;
            case '2':
                viewEntriesMenu();
                break;
            case '3':
                deleteEntryMenu();
                break;
            case '4':
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while(choice!= '4');
    return 0;
}