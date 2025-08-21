//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100

// Structure to store a contact
typedef struct {
    char name[50];
    char phone_number[20];
    int age;
} contact;

// Function to initialize the phone book
void init_phone_book(contact* phone_book) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        phone_book[i].name[0] = '\0';
        phone_book[i].phone_number[0] = '\0';
        phone_book[i].age = 0;
    }
}

// Function to add a contact to the phone book
void add_contact(contact* phone_book, char* name, char* phone_number) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            // Contact already exists, update the phone number
            strcpy(phone_book[i].phone_number, phone_number);
            break;
        }
    }
    if (i == PHONE_BOOK_SIZE) {
        // Contact does not exist, add a new one
        strcpy(phone_book[i].name, name);
        strcpy(phone_book[i].phone_number, phone_number);
        phone_book[i].age = get_age();
    }
}

// Function to get the age of a contact
int get_age() {
    // Generate a random age between 18 and 65
    int age = (rand() % 100) + 18;
    return age;
}

// Function to print the phone book
void print_phone_book(contact* phone_book) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%d. %s %s %d\n", i + 1, phone_book[i].name, phone_book[i].phone_number, phone_book[i].age);
    }
}

int main() {
    // Initialize the phone book
    contact phone_book[PHONE_BOOK_SIZE];
    init_phone_book(phone_book);

    // Add some contacts
    add_contact(phone_book, "John Doe", "555-1234");
    add_contact(phone_book, "Jane Smith", "555-5678");
    add_contact(phone_book, "Bob Johnson", "555-9012");

    // Print the phone book
    print_phone_book(phone_book);

    return 0;
}