//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 1000
#define MAX_NAME_LENGTH 256
#define MAX_PHONE_NUMBER_LENGTH 32

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phoneNumber[MAX_PHONE_NUMBER_LENGTH];
} phone_book_entry;

phone_book_entry phoneBook[PHONE_BOOK_SIZE];
int numEntries = 0;

void addEntry(char *name, char *phoneNumber) {
    if (numEntries >= PHONE_BOOK_SIZE) {
        printf("Phone book is full, cannot add any more entries.\n");
        return;
    }

    strcpy(phoneBook[numEntries].name, name);
    strcpy(phoneBook[numEntries].phoneNumber, phoneNumber);
    numEntries++;
}

void printEntries() {
    int i;
    for (i = 0; i < numEntries; i++) {
        printf("%d: %s %s\n", i, phoneBook[i].name, phoneBook[i].phoneNumber);
    }
}

int main() {
    srand(time(NULL));

    // Generate some random phone book entries
    for (int i = 0; i < 10; i++) {
        char name[MAX_NAME_LENGTH];
        char phoneNumber[MAX_PHONE_NUMBER_LENGTH];
        int len;

        len = rand() % (MAX_NAME_LENGTH - 1) + 1;
        for (int j = 0; j < len; j++) {
            name[j] = 'a' + (rand() % 26);
        }
        name[len] = '\0';

        len = rand() % (MAX_PHONE_NUMBER_LENGTH - 1) + 1;
        for (int j = 0; j < len; j++) {
            phoneNumber[j] = '0' + (rand() % 10);
        }
        phoneNumber[len] = '\0';

        addEntry(name, phoneNumber);
    }

    printEntries();

    return 0;
}