//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXNAME 20
#define MAXPHONE 10

typedef struct {
    char name[MAXNAME];
    char phone[MAXPHONE];
} PhoneBookEntry;

PhoneBookEntry *phoneBook;
int numEntries = 0;

void addEntry(char *name, char *phone) {
    if (numEntries >= MAXNAME) {
        printf("Phone book is full!\n");
        return;
    }
    strcpy(phoneBook[numEntries].name, name);
    strcpy(phoneBook[numEntries].phone, phone);
    numEntries++;
}

void deleteEntry(char *name) {
    int i;
    for (i = 0; i < numEntries; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            break;
        }
    }
    if (i == numEntries) {
        printf("Name not found!\n");
        return;
    }
    for (; i < numEntries - 1; i++) {
        phoneBook[i] = phoneBook[i + 1];
    }
    numEntries--;
}

void findEntry(char *name) {
    int i;
    for (i = 0; i < numEntries; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            break;
        }
    }
    if (i == numEntries) {
        printf("Name not found!\n");
        return;
    }
    printf("%s: %s\n", phoneBook[i].name, phoneBook[i].phone);
}

void printPhoneBook() {
    int i;
    for (i = 0; i < numEntries; i++) {
        printf("%s: %s\n", phoneBook[i].name, phoneBook[i].phone);
    }
}

int main() {
    phoneBook = malloc(MAXNAME * sizeof(PhoneBookEntry));
    if (phoneBook == NULL) {
        printf("Error allocating memory!\n");
        return 1;
    }
    addEntry("Alice", "555-1212");
    addEntry("Bob", "555-1213");
    addEntry("Carol", "555-1214");
    addEntry("Dave", "555-1215");
    addEntry("Eve", "555-1216");
    findEntry("Alice");
    deleteEntry("Carol");
    printPhoneBook();
    free(phoneBook);
    return 0;
}