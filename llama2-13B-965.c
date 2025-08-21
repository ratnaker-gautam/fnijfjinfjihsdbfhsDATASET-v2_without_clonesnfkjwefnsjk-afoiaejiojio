//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100
#define MAX_NAME_LEN 50
#define MAX_PHONE_LEN 20

// Structure to store phone book entry
typedef struct {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
} phone_entry;

// Function to initialize phone book
void init_phone_book(phone_entry *phone_book, int size) {
    int i;
    for (i = 0; i < size; i++) {
        phone_book[i].name[0] = '\0';
        phone_book[i].phone[0] = '\0';
    }
}

// Function to add a new entry to the phone book
void add_entry(phone_entry *phone_book, char *name, char *phone) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strlen(phone_book[i].name) < MAX_NAME_LEN &&
                strlen(phone_book[i].phone) < MAX_PHONE_LEN) {
            strcpy(phone_book[i].name, name);
            strcpy(phone_book[i].phone, phone);
            break;
        }
    }
    if (i == PHONE_BOOK_SIZE) {
        printf("Phone book is full! No more entries can be added.\n");
    }
}

// Function to search for an entry in the phone book
int search_entry(phone_entry *phone_book, char *name) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to remove an entry from the phone book
void remove_entry(phone_entry *phone_book, int index) {
    if (index < PHONE_BOOK_SIZE) {
        strcpy(phone_book[index].name, "");
        strcpy(phone_book[index].phone, "");
    }
}

// Function to display the phone book
void display_phone_book(phone_entry *phone_book) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%d. %s %s\n", i + 1, phone_book[i].name, phone_book[i].phone);
    }
}

int main() {
    phone_entry phone_book[PHONE_BOOK_SIZE];
    init_phone_book(phone_book, PHONE_BOOK_SIZE);

    // Add some entries to the phone book
    add_entry(phone_book, "John Doe", "555-1234");
    add_entry(phone_book, "Jane Doe", "555-5678");
    add_entry(phone_book, "Bob Smith", "555-9012");

    // Search for an entry in the phone book
    int index = search_entry(phone_book, "Jane Doe");
    if (index != -1) {
        printf("Jane Doe's phone number is %s\n", phone_book[index].phone);
    } else {
        printf("No such entry in the phone book\n");
    }

    // Remove an entry from the phone book
    remove_entry(phone_book, 1);

    // Display the phone book
    display_phone_book(phone_book);

    return 0;
}