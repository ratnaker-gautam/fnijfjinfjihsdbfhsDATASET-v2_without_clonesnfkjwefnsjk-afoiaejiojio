//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20

// Structure to store a contact
typedef struct {
    char name[MAX_NAME_LENGTH];
    char phoneNumber[MAX_PHONE_NUMBER_LENGTH];
} contact_t;

// Function to initialize the phone book
void initPhoneBook(contact_t *phoneBook, int size) {
    int i;
    for (i = 0; i < size; i++) {
        phoneBook[i].name[0] = '\0';
        phoneBook[i].phoneNumber[0] = '\0';
    }
}

// Function to add a contact to the phone book
void addContact(contact_t *phoneBook, const char *name, const char *phoneNumber) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strlen(phoneBook[i].name) < MAX_NAME_LENGTH &&
                strlen(phoneBook[i].phoneNumber) < MAX_PHONE_NUMBER_LENGTH) {
            strcpy(phoneBook[i].name, name);
            strcpy(phoneBook[i].phoneNumber, phoneNumber);
            break;
        }
    }
    if (i == PHONE_BOOK_SIZE) {
        printf("Phone book is full. Please delete some contacts before adding more.\n");
    }
}

// Function to search for a contact in the phone book
int searchContact(contact_t *phoneBook, const char *name) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to delete a contact from the phone book
void deleteContact(contact_t *phoneBook, int index) {
    if (index < PHONE_BOOK_SIZE) {
        memset(&phoneBook[index], 0, sizeof(contact_t));
    }
}

int main() {
    srand(time(NULL));

    // Initialize the phone book
    contact_t phoneBook[PHONE_BOOK_SIZE];
    initPhoneBook(phoneBook, PHONE_BOOK_SIZE);

    // Add some contacts to the phone book
    addContact(phoneBook, "John Doe", "555-1234");
    addContact(phoneBook, "Jane Doe", "555-5678");
    addContact(phoneBook, "Bob Smith", "555-9012");

    // Search for a contact in the phone book
    int index = searchContact(phoneBook, "Jane Doe");
    if (index != -1) {
        printf("Found contact %s with phone number %s\n", phoneBook[index].name, phoneBook[index].phoneNumber);
    } else {
        printf("Contact not found\n");
    }

    // Delete a contact from the phone book
    deleteContact(phoneBook, 1);

    // Print the remaining contacts in the phone book
    for (int i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (phoneBook[i].name[0] != '\0') {
            printf("%d: %s %s\n", i, phoneBook[i].name, phoneBook[i].phoneNumber);
        }
    }

    return 0;
}