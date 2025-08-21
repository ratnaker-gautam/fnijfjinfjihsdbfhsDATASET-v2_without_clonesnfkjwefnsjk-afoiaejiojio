//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100

// Define the structure of a phone book entry
typedef struct {
    char name[50];
    char phone[20];
} PhoneEntry;

// Function to add a new phone book entry
void addEntry(PhoneEntry* entries, int* numEntries) {
    char name[50];
    char phone[20];

    printf("Enter name: ");
    scanf("%s", name);

    printf("Enter phone number: ");
    scanf("%s", phone);

    strcpy(entries[*numEntries].name, name);
    strcpy(entries[*numEntries].phone, phone);

    (*numEntries)++;
}

// Function to search for a phone book entry by name
int searchEntry(PhoneEntry* entries, int numEntries, char* name) {
    int i;

    for (i = 0; i < numEntries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("Phone number for %s: %s\n", name, entries[i].phone);
            return 1;
        }
    }

    printf("No entry found for %s.\n", name);
    return 0;
}

// Function to print all phone book entries
void printEntries(PhoneEntry* entries, int numEntries) {
    int i;

    printf("Phone book:\n");
    for (i = 0; i < numEntries; i++) {
        printf("%s - %s\n", entries[i].name, entries[i].phone);
    }
}

// Main function
int main() {
    PhoneEntry entries[MAX_ENTRIES];
    int numEntries = 0;

    printf("Welcome to the phone book!\n");
    while (1) {
        printf("1. Add entry\n2. Search entry\n3. Print entries\n4. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            addEntry(entries, &numEntries);
            break;
        case 2:
            char name[50];
            printf("Enter name to search: ");
            scanf("%s", name);
            searchEntry(entries, numEntries, name);
            break;
        case 3:
            printEntries(entries, numEntries);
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