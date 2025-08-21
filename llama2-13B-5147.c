//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>

#define MAX_NAME_LEN 256
#define MAX_PHONE_NUMBER_LEN 20

// Global variables
char *phoneBook[100];
int numEntries = 0;

void initPhoneBook() {
    // Initialize phone book with some funny entries
    phoneBook[0] = "Ken Thompson's Phone Book";
    phoneBook[1] = "1-800-CALL-KEN";
    phoneBook[2] = "Ken's Home Phone";
    phoneBook[3] = "555-1234";
    phoneBook[4] = "Ken's Cell Phone";
    phoneBook[5] = "555-555-5555";
    phoneBook[6] = "Ken's Fax Number";
    phoneBook[7] = "555-0199";
    phoneBook[8] = "Ken's Email Address";
    phoneBook[9] = "ken@belllabs.com";
    numEntries = 10;
}

void addEntry(char *name, char *phoneNumber) {
    // Check if the name is already in the phone book
    int i;
    for (i = 0; i < numEntries; i++) {
        if (strcmp(phoneBook[i], name) == 0) {
            printf("Error: %s already in phone book!\n", name);
            return;
        }
    }

    // Allocate memory for the new entry
    char *newEntry = (char *)malloc(strlen(name) + strlen(phoneNumber) + 2);
    sprintf(newEntry, "%s %s", name, phoneNumber);

    // Add the new entry to the phone book
    phoneBook[numEntries] = newEntry;
    numEntries++;
}

void lookupEntry(char *name) {
    // Search the phone book for the given name
    int i;
    for (i = 0; i < numEntries; i++) {
        if (strcmp(phoneBook[i], name) == 0) {
            printf("Found: %s %s\n", name, phoneBook[i]);
            return;
        }
    }

    // If the name is not found, print an error message
    printf("Not found: %s\n", name);
}

int main() {
    initPhoneBook();

    // Test the addEntry function
    addEntry("Ken", "555-1234");
    addEntry("Roberta", "555-555-5555");
    addEntry("Bill", "555-1111");

    // Test the lookupEntry function
    lookupEntry("Ken");
    lookupEntry("Roberta");
    lookupEntry("Bill");

    return 0;
}