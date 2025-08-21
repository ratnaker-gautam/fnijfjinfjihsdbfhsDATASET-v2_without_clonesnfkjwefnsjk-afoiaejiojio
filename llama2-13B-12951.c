//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PHONE_BOOK_SIZE 100
#define MAX_NAME_LENGTH 20
#define MAX_PHONE_NUMBER_LENGTH 15

typedef struct phone_book {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} phone_book;

phone_book phone_book_array[PHONE_BOOK_SIZE];
int phone_book_size = 0;

void add_phone_book(char *name, char *phone_number) {
    if (phone_book_size == PHONE_BOOK_SIZE) {
        printf("Phone book is full. Please delete some entries before adding more.\n");
        return;
    }

    strcpy(phone_book_array[phone_book_size].name, name);
    strcpy(phone_book_array[phone_book_size].phone_number, phone_number);
    phone_book_size++;
}

void delete_phone_book(int index) {
    if (index < 0 || index >= phone_book_size) {
        printf("Invalid index. Please enter a valid index to delete.\n");
        return;
    }

    strcpy(phone_book_array[index].name, "");
    strcpy(phone_book_array[index].phone_number, "");
    phone_book_size--;
}

void search_phone_book(char *name) {
    int i;
    for (i = 0; i < phone_book_size; i++) {
        if (strcmp(name, phone_book_array[i].name) == 0) {
            printf("Found %s with phone number %s\n", name, phone_book_array[i].phone_number);
            return;
        }
    }

    printf("Not found\n");
}

int main() {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];

    // Example usage
    add_phone_book("John Doe", "555-1234");
    add_phone_book("Jane Doe", "555-5678");
    add_phone_book("Bob Smith", "555-9012");

    // Search for a name
    search_phone_book("Jane Doe");

    // Delete a name
    delete_phone_book(1);

    return 0;
}