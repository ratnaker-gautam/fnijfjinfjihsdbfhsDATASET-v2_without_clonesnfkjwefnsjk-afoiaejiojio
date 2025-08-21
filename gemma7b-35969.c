//Gemma-7B DATASET v1.0 Category: Phone Book ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_NAME_LENGTH 20
#define MAX_PHONE_NUMBER_LENGTH 20

typedef struct PhoneBookEntry {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} PhoneBookEntry;

PhoneBookEntry phoneBook[100];

void addEntry(char *name, char *phone_number) {
    int i = 0;
    for (; i < 100; i++) {
        if (phoneBook[i].name[0] == '\0') {
            strcpy(phoneBook[i].name, name);
            strcpy(phoneBook[i].phone_number, phone_number);
            return;
        }
    }

    printf("Error: Phone book is full.\n");
}

void searchEntry(char *name) {
    int i = 0;
    for (; i < 100; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            printf("Name: %s\n", phoneBook[i].name);
            printf("Phone number: %s\n", phoneBook[i].phone_number);
            return;
        }
    }

    printf("Error: No entry found for that name.\n");
}

int main() {
    addEntry("John Doe", "555-123-4567");
    addEntry("Jane Doe", "555-246-8901");
    addEntry("Peter Pan", "555-321-9843");

    searchEntry("John Doe");
    searchEntry("Jane Doe");
    searchEntry("Peter Pan");

    return 0;
}