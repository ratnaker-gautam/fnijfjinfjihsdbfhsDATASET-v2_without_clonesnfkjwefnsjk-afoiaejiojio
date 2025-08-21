//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_NAME_LENGTH 256
#define MAX_PHONE_NUMBER_LENGTH 20
#define MAX_ADDRESS_LENGTH 256

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
    char address[MAX_ADDRESS_LENGTH];
} contact_t;

typedef struct {
    int count;
    contact_t contacts[100];
} phone_book_t;

void initialize_phone_book(phone_book_t *phone_book) {
    phone_book->count = 0;
}

void add_contact(phone_book_t *phone_book, const char *name, const char *phone_number, const char *address) {
    if (phone_book->count == 100) {
        printf("Phone book is full, cannot add any more contacts.\n");
        return;
    }

    contact_t new_contact;
    strcpy(new_contact.name, name);
    strcpy(new_contact.phone_number, phone_number);
    strcpy(new_contact.address, address);

    phone_book->contacts[phone_book->count] = new_contact;
    phone_book->count++;
}

void print_phone_book(phone_book_t *phone_book) {
    for (int i = 0; i < phone_book->count; i++) {
        printf("%d: %s %s %s\n", i, phone_book->contacts[i].name, phone_book->contacts[i].phone_number, phone_book->contacts[i].address);
    }
}

int main() {
    phone_book_t phone_book;
    initialize_phone_book(&phone_book);

    add_contact(&phone_book, "John Doe", "555-1234", "123 Main St");
    add_contact(&phone_book, "Jane Doe", "555-5678", "456 Elm St");
    add_contact(&phone_book, "Bob Smith", "555-9012", "789 Oak St");

    print_phone_book(&phone_book);

    return 0;
}