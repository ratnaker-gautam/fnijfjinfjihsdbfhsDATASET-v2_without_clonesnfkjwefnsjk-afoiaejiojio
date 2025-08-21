//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_NAME_LENGTH 256
#define MAX_PHONE_NUMBER_LENGTH 32
#define MAX_ADDRESS_LENGTH 256

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
    char address[MAX_ADDRESS_LENGTH];
} contact_t;

typedef struct {
    contact_t contacts[10];
    int num_contacts;
} phone_book_t;

void init_phone_book(phone_book_t *phone_book) {
    memset(phone_book, 0, sizeof(phone_book_t));
}

void add_contact(phone_book_t *phone_book, const char *name, const char *phone_number, const char *address) {
    if (phone_book->num_contacts >= sizeof(phone_book->contacts) / sizeof(phone_book->contacts[0])) {
        printf("Phone book is full. Cannot add more contacts.\n");
        return;
    }
    strcpy(phone_book->contacts[phone_book->num_contacts].name, name);
    strcpy(phone_book->contacts[phone_book->num_contacts].phone_number, phone_number);
    strcpy(phone_book->contacts[phone_book->num_contacts].address, address);
    phone_book->num_contacts++;
}

void print_phone_book(phone_book_t *phone_book) {
    int i;
    for (i = 0; i < phone_book->num_contacts; i++) {
        printf("%d: %s %s %s\n", i, phone_book->contacts[i].name, phone_book->contacts[i].phone_number, phone_book->contacts[i].address);
    }
}

int main() {
    phone_book_t phone_book;
    init_phone_book(&phone_book);

    // Add some contacts
    add_contact(&phone_book, "John Doe", "555-1234", "123 Main St");
    add_contact(&phone_book, "Jane Doe", "555-5678", "456 Elm St");
    add_contact(&phone_book, "Bob Smith", "555-9012", "789 Oak St");

    // Print the phone book
    print_phone_book(&phone_book);

    return 0;
}