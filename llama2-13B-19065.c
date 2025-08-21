//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 20
#define MAX_PHONE_NUMBER_LENGTH 10

// Define the kingdom's phone book structure
typedef struct {
    char name[MAX_NAME_LENGTH];
    char phoneNumber[MAX_PHONE_NUMBER_LENGTH];
} knight;

// Declare the phone book array
knight phoneBook[10];

// Function to add a new knight to the phone book
void addKnight(char *name, char *phoneNumber) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(phoneBook[i].name, name) != 0) {
            break;
        }
    }
    if (i == 10) {
        printf("The kingdom's phone book is full! No more knights can be added.\n");
        return;
    }
    strcpy(phoneBook[i].name, name);
    strcpy(phoneBook[i].phoneNumber, phoneNumber);
}

// Function to search the phone book for a specific knight
knight *findKnight(char *name) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            return &phoneBook[i];
        }
    }
    return NULL;
}

// Function to print the phone book
void printPhoneBook() {
    int i;
    for (i = 0; i < 10; i++) {
        printf("%d. %s %s\n", i + 1, phoneBook[i].name, phoneBook[i].phoneNumber);
    }
}

int main() {
    // Add some knights to the phone book
    addKnight("Sir Lancelot", "555-1234");
    addKnight("Lady Guinevere", "555-5678");
    addKnight("Sir Gawain", "555-9012");

    // Search the phone book for a specific knight
    knight *knightFound = findKnight("Sir Lancelot");
    if (knightFound != NULL) {
        printf("Sir Lancelot's phone number is: %s\n", knightFound->phoneNumber);
    } else {
        printf("Sir Lancelot could not be found in the phone book.\n");
    }

    // Print the phone book
    printPhoneBook();

    return 0;
}