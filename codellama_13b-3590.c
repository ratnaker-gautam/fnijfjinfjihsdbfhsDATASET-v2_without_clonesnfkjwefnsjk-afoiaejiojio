//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: satisfied
/*
 * Unique C Phone Book example program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 30
#define MAX_NUMBER_LENGTH 15

typedef struct {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];
} PhoneBookEntry;

void addEntry(PhoneBookEntry* phoneBook, int* size, char* name, char* number) {
    PhoneBookEntry newEntry;
    strcpy(newEntry.name, name);
    strcpy(newEntry.number, number);
    phoneBook[*size] = newEntry;
    (*size)++;
}

void displayEntries(PhoneBookEntry* phoneBook, int size) {
    for (int i = 0; i < size; i++) {
        printf("%s - %s\n", phoneBook[i].name, phoneBook[i].number);
    }
}

void searchEntry(PhoneBookEntry* phoneBook, int size, char* name) {
    for (int i = 0; i < size; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            printf("Found entry for %s: %s\n", name, phoneBook[i].number);
            return;
        }
    }
    printf("Entry not found for %s\n", name);
}

void updateEntry(PhoneBookEntry* phoneBook, int size, char* name, char* newNumber) {
    for (int i = 0; i < size; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            strcpy(phoneBook[i].number, newNumber);
            printf("Updated entry for %s: %s\n", name, phoneBook[i].number);
            return;
        }
    }
    printf("Entry not found for %s\n", name);
}

void deleteEntry(PhoneBookEntry* phoneBook, int* size, char* name) {
    for (int i = 0; i < *size; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            for (int j = i; j < *size - 1; j++) {
                phoneBook[j] = phoneBook[j + 1];
            }
            (*size)--;
            printf("Deleted entry for %s\n", name);
            return;
        }
    }
    printf("Entry not found for %s\n", name);
}

int main() {
    PhoneBookEntry phoneBook[100];
    int size = 0;

    addEntry(phoneBook, &size, "John", "123-456-7890");
    addEntry(phoneBook, &size, "Jane", "987-654-3210");
    addEntry(phoneBook, &size, "Bob", "098-765-4321");

    displayEntries(phoneBook, size);

    searchEntry(phoneBook, size, "Jane");

    updateEntry(phoneBook, size, "Bob", "111-222-3333");

    deleteEntry(phoneBook, &size, "John");

    displayEntries(phoneBook, size);

    return 0;
}