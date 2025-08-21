//Falcon2-11B DATASET v1.0 Category: Phone Book ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

struct PhoneBook {
    char name[100];
    int phoneNumber;
};

typedef struct PhoneBook PhoneBook;

int main() {
    int choice;

    PhoneBook phoneBook[100];

    do {
        printf("1. Add a new entry\n");
        printf("2. Display all entries\n");
        printf("3. Search for an entry\n");
        printf("4. Delete an entry\n");
        printf("5. Update an entry\n");
        printf("6. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addEntry(phoneBook);
                break;
            case 2:
                displayEntries(phoneBook);
                break;
            case 3:
                searchEntry(phoneBook);
                break;
            case 4:
                deleteEntry(phoneBook);
                break;
            case 5:
                updateEntry(phoneBook);
                break;
            case 6:
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 6);

    return 0;
}

void addEntry(PhoneBook* phoneBook) {
    char name[100];
    int phoneNumber;

    printf("Enter the name: ");
    scanf("%s", name);

    printf("Enter the phone number: ");
    scanf("%d", &phoneNumber);

    PhoneBook newEntry = {name, phoneNumber};
    phoneBook[getFreeEntryIndex(phoneBook)] = newEntry;
}

void displayEntries(PhoneBook* phoneBook) {
    for (int i = 0; i < 100; i++) {
        if (phoneBook[i].name[0]!= '\0') {
            printf("Name: %s, Phone Number: %d\n", phoneBook[i].name, phoneBook[i].phoneNumber);
        }
    }
}

void searchEntry(PhoneBook* phoneBook) {
    char name[100];

    printf("Enter the name to search for: ");
    scanf("%s", name);

    for (int i = 0; i < 100; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            printf("Name: %s, Phone Number: %d\n", phoneBook[i].name, phoneBook[i].phoneNumber);
        }
    }
}

void deleteEntry(PhoneBook* phoneBook) {
    char name[100];

    printf("Enter the name to delete: ");
    scanf("%s", name);

    for (int i = 0; i < 100; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            phoneBook[i].name[0] = '\0';
        }
    }
}

void updateEntry(PhoneBook* phoneBook) {
    char name[100];
    int phoneNumber;

    printf("Enter the name to update: ");
    scanf("%s", name);

    printf("Enter the new phone number: ");
    scanf("%d", &phoneNumber);

    for (int i = 0; i < 100; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            phoneBook[i].phoneNumber = phoneNumber;
        }
    }
}

int getFreeEntryIndex(PhoneBook* phoneBook) {
    int index = 0;

    while (phoneBook[index].name[0]!= '\0') {
        index++;
    }

    return index;
}