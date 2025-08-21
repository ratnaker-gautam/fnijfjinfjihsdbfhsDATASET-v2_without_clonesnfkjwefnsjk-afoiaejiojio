//Gemma-7B DATASET v1.0 Category: Phone Book ; Style: calm
#include <stdio.h>
#include <string.h>

#define MAX_ENTRIES 10

typedef struct PhoneBookEntry {
    char name[50];
    char number[20];
} PhoneBookEntry;

PhoneBookEntry phoneBook[MAX_ENTRIES];

void insertEntry(PhoneBookEntry entry) {
    int i = 0;
    for (; i < MAX_ENTRIES && phoneBook[i].name[0] != '\0'; i++) {}
    phoneBook[i] = entry;
}

void searchEntry(char *name) {
    int i = 0;
    for (; phoneBook[i].name[0] != '\0'; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            printf("Phone number: %s\n", phoneBook[i].number);
            return;
        }
    }
    printf("No entry found.\n");
}

int main() {
    insertEntry(
        (PhoneBookEntry) {
            .name = "John Doe",
            .number = "555-123-4567"
        }
    );
    insertEntry(
        (PhoneBookEntry) {
            .name = "Jane Doe",
            .number = "555-456-7890"
        }
    );
    insertEntry(
        (PhoneBookEntry) {
            .name = "Peter Pan",
            .number = "555-234-6789"
        }
    );

    searchEntry("John Doe");
    searchEntry("Jane Doe");
    searchEntry("Peter Pan");
    searchEntry("Mary Poppins");

    return 0;
}