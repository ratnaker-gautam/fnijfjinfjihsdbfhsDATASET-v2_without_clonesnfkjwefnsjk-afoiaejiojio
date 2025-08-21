//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100
#define PHONE_NUMBER_LEN 10

// Structure to store phone book entries
typedef struct {
    char name[50];
    char phone_number[PHONE_NUMBER_LEN];
} phone_book_entry;

// Function to initialize phone book
void init_phone_book(phone_book_entry *phone_book, int size) {
    int i;

    for (i = 0; i < size; i++) {
        phone_book[i].name[0] = '\0';
        phone_book[i].phone_number[0] = '\0';
    }
}

// Function to add a new entry to the phone book
void add_entry(phone_book_entry *phone_book, const char *name, const char *phone_number) {
    int i;

    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strlen(phone_book[i].name) == 0 || strlen(phone_book[i].phone_number) == 0) {
            strcpy(phone_book[i].name, name);
            strcpy(phone_book[i].phone_number, phone_number);
            break;
        }
    }
}

// Function to search for a phone number in the phone book
int search_phone_number(phone_book_entry *phone_book, const char *phone_number) {
    int i;

    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].phone_number, phone_number) == 0) {
            return i;
        }
    }

    return -1;
}

// Function to delete a phone number from the phone book
void delete_entry(phone_book_entry *phone_book, int index) {
    memset(&phone_book[index], 0, sizeof(phone_book_entry));
}

// Function to print the phone book
void print_phone_book(phone_book_entry *phone_book) {
    int i;

    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%d. %s %s\n", i + 1, phone_book[i].name, phone_book[i].phone_number);
    }
}

int main() {
    phone_book_entry phone_book[PHONE_BOOK_SIZE];
    init_phone_book(phone_book, PHONE_BOOK_SIZE);

    // Add some entries to the phone book
    add_entry(phone_book, "John Doe", "123-4567");
    add_entry(phone_book, "Jane Doe", "987-6543");
    add_entry(phone_book, "Bob Smith", "678-9012");

    // Search for a phone number
    int index = search_phone_number(phone_book, "678-9012");
    if (index != -1) {
        printf("Found phone number %s at index %d\n", phone_book[index].phone_number, index + 1);
    } else {
        printf("Phone number not found\n");
    }

    // Delete an entry
    delete_entry(phone_book, 1);

    // Print the phone book
    print_phone_book(phone_book);

    return 0;
}