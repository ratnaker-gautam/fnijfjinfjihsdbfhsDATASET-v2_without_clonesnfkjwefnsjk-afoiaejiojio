//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: light-weight
/*
 * Unique C Phone Book Example Program
 *
 * This program allows the user to add, delete, and search for phone numbers in a phone book.
 */

#include <stdio.h>
#include <string.h>

#define MAX_NAME_LENGTH 30
#define MAX_NUM_LENGTH 15

typedef struct {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUM_LENGTH];
} PhoneEntry;

void addEntry(PhoneEntry *phoneBook, int *numEntries) {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUM_LENGTH];

    printf("Enter name: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Enter number: ");
    fgets(number, MAX_NUM_LENGTH, stdin);
    number[strcspn(number, "\n")] = '\0';

    PhoneEntry entry;
    strcpy(entry.name, name);
    strcpy(entry.number, number);
    phoneBook[*numEntries] = entry;
    (*numEntries)++;
}

void deleteEntry(PhoneEntry *phoneBook, int *numEntries) {
    char name[MAX_NAME_LENGTH];

    printf("Enter name: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = '\0';

    for (int i = 0; i < *numEntries; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            for (int j = i; j < *numEntries - 1; j++) {
                phoneBook[j] = phoneBook[j + 1];
            }
            (*numEntries)--;
            break;
        }
    }
}

void searchEntry(PhoneEntry *phoneBook, int numEntries) {
    char name[MAX_NAME_LENGTH];

    printf("Enter name: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = '\0';

    for (int i = 0; i < numEntries; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            printf("Number: %s\n", phoneBook[i].number);
            break;
        }
    }
}

int main() {
    PhoneEntry phoneBook[100];
    int numEntries = 0;

    char choice;
    do {
        printf("Enter your choice:\n");
        printf("a) Add an entry\n");
        printf("d) Delete an entry\n");
        printf("s) Search an entry\n");
        printf("q) Quit\n");

        choice = getchar();

        switch (choice) {
        case 'a':
            addEntry(phoneBook, &numEntries);
            break;
        case 'd':
            deleteEntry(phoneBook, &numEntries);
            break;
        case 's':
            searchEntry(phoneBook, numEntries);
            break;
        case 'q':
            break;
        default:
            printf("Invalid choice\n");
        }
    } while (choice != 'q');

    return 0;
}