//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LENGTH 50
#define PHONE_LENGTH 15

typedef struct Contact {
    char name[NAME_LENGTH];
    char phone[PHONE_LENGTH];
} Contact;

typedef struct AddressBook {
    Contact* contacts;
    int size;
    int capacity;
} AddressBook;

AddressBook* create_address_book(int capacity);
void add_contact(AddressBook* book, const char* name, const char* phone);
void delete_contact(AddressBook* book, const char* name);
void view_contacts(const AddressBook* book);
void free_address_book(AddressBook* book);

int main() {
    AddressBook* book = create_address_book(5);
    
    add_contact(book, "John Doe", "123-456-7890");
    add_contact(book, "Jane Smith", "987-654-3210");
    add_contact(book, "Alice Johnson", "555-555-5555");
    
    printf("Current Contacts:\n");
    view_contacts(book);
    
    delete_contact(book, "Jane Smith");
    printf("\nContacts after deletion:\n");
    view_contacts(book);
    
    free_address_book(book);
    return 0;
}

AddressBook* create_address_book(int capacity) {
    AddressBook* book = (AddressBook*)malloc(sizeof(AddressBook));
    if (book == NULL) {
        fprintf(stderr, "Failed to allocate memory for Address Book\n");
        exit(EXIT_FAILURE);
    }
    book->contacts = (Contact*)malloc(capacity * sizeof(Contact));
    if (book->contacts == NULL) {
        fprintf(stderr, "Failed to allocate memory for contacts\n");
        free(book);
        exit(EXIT_FAILURE);
    }
    book->size = 0;
    book->capacity = capacity;
    return book;
}

void add_contact(AddressBook* book, const char* name, const char* phone) {
    if (book->size >= book->capacity) {
        book->capacity *= 2;
        book->contacts = (Contact*)realloc(book->contacts, book->capacity * sizeof(Contact));
        if (book->contacts == NULL) {
            fprintf(stderr, "Failed to reallocate memory for contacts\n");
            exit(EXIT_FAILURE);
        }
    }
    strncpy(book->contacts[book->size].name, name, NAME_LENGTH);
    strncpy(book->contacts[book->size].phone, phone, PHONE_LENGTH);
    book->size++;
}

void delete_contact(AddressBook* book, const char* name) {
    for (int i = 0; i < book->size; i++) {
        if (strcmp(book->contacts[i].name, name) == 0) {
            for (int j = i; j < book->size - 1; j++) {
                book->contacts[j] = book->contacts[j + 1]; // Shift contacts left
            }
            book->size--;
            printf("Deleted contact: %s\n", name);
            return;
        }
    }
    printf("Contact '%s' not found.\n", name);
}

void view_contacts(const AddressBook* book) {
    for (int i = 0; i < book->size; i++) {
        printf("Name: %s, Phone: %s\n", book->contacts[i].name, book->contacts[i].phone);
    }
}

void free_address_book(AddressBook* book) {
    free(book->contacts);
    free(book);
}