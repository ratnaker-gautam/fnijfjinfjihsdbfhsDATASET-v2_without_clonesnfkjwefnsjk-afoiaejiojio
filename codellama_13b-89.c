//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PHONE_BOOK_SIZE 1000
#define MAX_NAME_LENGTH 20
#define MAX_PHONE_NUMBER_LENGTH 15

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} phone_book_entry;

int main() {
    phone_book_entry phone_book[MAX_PHONE_BOOK_SIZE];
    int phone_book_size = 0;

    // Initialize phone book
    for (int i = 0; i < MAX_PHONE_BOOK_SIZE; i++) {
        phone_book[i].name[0] = '\0';
        phone_book[i].phone_number[0] = '\0';
    }

    // Add phone numbers to phone book
    while (phone_book_size < MAX_PHONE_BOOK_SIZE) {
        printf("Enter name: ");
        scanf("%s", phone_book[phone_book_size].name);
        printf("Enter phone number: ");
        scanf("%s", phone_book[phone_book_size].phone_number);
        phone_book_size++;
    }

    // Search for a phone number by name
    char name[MAX_NAME_LENGTH];
    printf("Enter name to search for: ");
    scanf("%s", name);
    for (int i = 0; i < phone_book_size; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            printf("Phone number for %s is %s\n", name, phone_book[i].phone_number);
            break;
        }
    }

    // Print all phone numbers
    for (int i = 0; i < phone_book_size; i++) {
        printf("%s: %s\n", phone_book[i].name, phone_book[i].phone_number);
    }

    return 0;
}