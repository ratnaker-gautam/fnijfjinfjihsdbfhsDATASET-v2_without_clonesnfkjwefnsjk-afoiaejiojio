//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100
#define NAME_LEN 20
#define PHONE_LEN 20

// Structure to store phone book entries
typedef struct {
    char name[NAME_LEN];
    char phone[PHONE_LEN];
} phone_entry_t;

// Function to initialize phone book
void init_phone_book(phone_entry_t *phone_book, int size) {
    int i;
    for (i = 0; i < size; i++) {
        phone_book[i].name[0] = '\0';
        phone_book[i].phone[0] = '\0';
    }
}

// Function to add a new entry to the phone book
void add_entry(phone_entry_t *phone_book, char *name, char *phone) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strlen(phone_book[i].name) == 0 || strlen(phone_book[i].phone) == 0) {
            break;
        }
    }
    if (i == PHONE_BOOK_SIZE) {
        printf("Phone book is full, cannot add more entries!\n");
        return;
    }
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].phone, phone);
}

// Function to search for a name in the phone book
char *search_name(phone_entry_t *phone_book, char *name) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return phone_book[i].phone;
        }
    }
    return NULL;
}

// Function to print the phone book
void print_phone_book(phone_entry_t *phone_book) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%d: %s %s\n", i, phone_book[i].name, phone_book[i].phone);
    }
}

int main() {
    phone_entry_t phone_book[PHONE_BOOK_SIZE];
    init_phone_book(phone_book, PHONE_BOOK_SIZE);

    // Add some entries to the phone book
    add_entry(phone_book, "John Doe", "555-1234");
    add_entry(phone_book, "Jane Doe", "555-5678");
    add_entry(phone_book, "Bob Smith", "555-9012");

    // Search for a name in the phone book
    char *phone = search_name(phone_book, "Jane Doe");
    if (phone != NULL) {
        printf("Jane Doe's phone number is %s\n", phone);
    } else {
        printf("No such name in the phone book\n");
    }

    // Print the phone book
    print_phone_book(phone_book);

    return 0;
}