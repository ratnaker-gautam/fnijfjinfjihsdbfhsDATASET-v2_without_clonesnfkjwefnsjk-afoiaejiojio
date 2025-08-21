//Gemma-7B DATASET v1.0 Category: Phone Book ; Style: peaceful
#include <stdio.h>
#include <string.h>

#define MAX_NAME_LENGTH 20

typedef struct PhoneBookEntry {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NAME_LENGTH];
} PhoneBookEntry;

PhoneBookEntry phoneBook[100];

void addEntry(char *name, char *number) {
    int i = 0;
    for (; phoneBook[i].name[0] != '\0'; i++) {}
    phoneBook[i].name[0] = name[0];
    phoneBook[i].name[1] = name[1];
    phoneBook[i].number[0] = number[0];
    phoneBook[i].number[1] = number[1];
    phoneBook[i].number[2] = number[2];
    phoneBook[i].number[3] = number[3];
    phoneBook[i].number[4] = number[4];
    phoneBook[i].number[5] = number[5];
    phoneBook[i].number[6] = number[6];
    phoneBook[i].number[7] = number[7];
    phoneBook[i].number[8] = number[8];
    phoneBook[i].number[9] = number[9];
    phoneBook[i].number[10] = '\0';
}

void searchEntry(char *name) {
    int i = 0;
    for (; phoneBook[i].name[0] != '\0'; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            printf("Name: %s\n", phoneBook[i].name);
            printf("Number: %s\n", phoneBook[i].number);
            break;
        }
    }
    if (phoneBook[i].name[0] == '\0') {
        printf("No entry found for name: %s\n", name);
    }
}

int main() {
    addEntry("John Doe", "123-456-7890");
    addEntry("Jane Doe", "456-789-0123");
    addEntry("Bill Smith", "321-465-8901");
    addEntry("Mary Johnson", "548-123-6482");

    searchEntry("John Doe");
    searchEntry("Jane Doe");
    searchEntry("Bob Smith");

    return 0;
}