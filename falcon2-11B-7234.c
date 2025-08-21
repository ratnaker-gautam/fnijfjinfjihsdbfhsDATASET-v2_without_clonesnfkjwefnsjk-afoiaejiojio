//Falcon2-11B DATASET v1.0 Category: Phone Book ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the PhoneBook struct
typedef struct {
    char name[50];
    char phone[15];
} PhoneBook;

// Define the PhoneBookArray array
PhoneBook PhoneBookArray[10];

// Function to add a phone book entry
void addPhoneBookEntry(char name[], char phone[]) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(PhoneBookArray[i].name, name) == 0) {
            strcpy(PhoneBookArray[i].phone, phone);
            return;
        }
    }
    printf("Phone book entry already exists.\n");
}

// Function to search for a phone book entry
char* searchPhoneBookEntry(char name[]) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(PhoneBookArray[i].name, name) == 0) {
            return PhoneBookArray[i].phone;
        }
    }
    return NULL;
}

// Function to display all phone book entries
void displayPhoneBookEntries() {
    int i;
    printf("Phone Book Entries:\n");
    for (i = 0; i < 10; i++) {
        printf("Name: %s\n", PhoneBookArray[i].name);
        printf("Phone: %s\n", PhoneBookArray[i].phone);
    }
}

// Main function
int main() {
    char name[50], phone[15];
    printf("Enter name: ");
    fgets(name, sizeof(name), stdin);
    printf("Enter phone number: ");
    fgets(phone, sizeof(phone), stdin);
    addPhoneBookEntry(name, phone);
    displayPhoneBookEntries();
    return 0;
}