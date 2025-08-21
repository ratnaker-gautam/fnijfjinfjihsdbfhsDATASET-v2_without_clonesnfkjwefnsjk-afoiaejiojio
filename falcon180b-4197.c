//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 50
#define MAX_NUMBER_LENGTH 15
#define MAX_ENTRIES 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];
} PhoneBookEntry;

void addEntry(PhoneBookEntry entries[], int numEntries) {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];

    printf("Enter name (up to %d characters): ", MAX_NAME_LENGTH);
    fgets(name, MAX_NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Enter phone number (up to %d characters): ", MAX_NUMBER_LENGTH);
    fgets(number, MAX_NUMBER_LENGTH, stdin);
    number[strcspn(number, "\n")] = '\0';

    strcpy(entries[numEntries].name, name);
    strcpy(entries[numEntries].number, number);

    numEntries++;
}

void printEntries(PhoneBookEntry entries[], int numEntries) {
    int i;

    for (i = 0; i < numEntries; i++) {
        printf("%s: %s\n", entries[i].name, entries[i].number);
    }
}

void searchEntry(PhoneBookEntry entries[], int numEntries, char searchName[]) {
    int i;

    for (i = 0; i < numEntries; i++) {
        if (strcmp(entries[i].name, searchName) == 0) {
            printf("Found entry for %s:\n", searchName);
            printf("Phone number: %s\n", entries[i].number);
            return;
        }
    }

    printf("No entry found for %s.\n", searchName);
}

int main() {
    PhoneBookEntry entries[MAX_ENTRIES];
    int numEntries = 0;

    while (numEntries < MAX_ENTRIES) {
        printf("1. Add entry\n2. Print entries\n3. Search entry\n4. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addEntry(entries, numEntries);
                break;
            case 2:
                printEntries(entries, numEntries);
                break;
            case 3:
                char searchName[MAX_NAME_LENGTH];
                printf("Enter name to search: ");
                fgets(searchName, MAX_NAME_LENGTH, stdin);
                searchName[strcspn(searchName, "\n")] = '\0';
                searchEntry(entries, numEntries, searchName);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}