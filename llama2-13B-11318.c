//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 1000
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phoneNumber[MAX_PHONE_NUMBER_LENGTH];
} phoneBookEntry;

phoneBookEntry phoneBook[PHONE_BOOK_SIZE];
int currentSize = 0;

void addEntry(char *name, char *phoneNumber) {
    if (currentSize == PHONE_BOOK_SIZE) {
        printf("Phone book is full. Please delete some entries before adding new ones.\n");
        return;
    }

    strcpy(phoneBook[currentSize].name, name);
    strcpy(phoneBook[currentSize].phoneNumber, phoneNumber);
    currentSize++;
}

void deleteEntry(int index) {
    if (index < 0 || index >= currentSize) {
        printf("Invalid index. Please try again.\n");
        return;
    }

    strcpy(phoneBook[index].name, "");
    strcpy(phoneBook[index].phoneNumber, "");
    currentSize--;
}

void searchEntry(char *name) {
    int i;
    for (i = 0; i < currentSize; i++) {
        if (strcmp(name, phoneBook[i].name) == 0) {
            printf("Found entry for %s with phone number %s\n", name, phoneBook[i].phoneNumber);
            return;
        }
    }

    printf("No entry found for %s\n", name);
}

int main() {
    srand(time(NULL));

    // Add some entries to the phone book
    addEntry("John Doe", "555-1234");
    addEntry("Jane Doe", "555-5678");
    addEntry("Bob Smith", "555-9012");

    // Delete some entries from the phone book
    deleteEntry(1);
    deleteEntry(2);

    // Search for an entry in the phone book
    searchEntry("John Doe");

    return 0;
}