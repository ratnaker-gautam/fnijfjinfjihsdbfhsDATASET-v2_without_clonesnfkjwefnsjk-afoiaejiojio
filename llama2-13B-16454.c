//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100
#define MAX_NAME_LENGTH 25
#define MAX_PHONE_NUMBER_LENGTH 15

typedef struct phone_book {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} phone_book;

phone_book phone_book_array[PHONE_BOOK_SIZE];
int current_size = 0;

void insert_phone_book(char *name, char *phone_number) {
    if (current_size == PHONE_BOOK_SIZE) {
        printf("Phone book is full, cannot insert more entries.\n");
        return;
    }

    strcpy(phone_book_array[current_size].name, name);
    strcpy(phone_book_array[current_size].phone_number, phone_number);
    current_size++;
}

void search_phone_book(char *name) {
    int i;
    for (i = 0; i < current_size; i++) {
        if (strcmp(name, phone_book_array[i].name) == 0) {
            printf("Found: %s\n", name);
            printf("Phone Number: %s\n", phone_book_array[i].phone_number);
            return;
        }
    }
    printf("Not found.\n");
}

void delete_phone_book(char *name) {
    int i;
    for (i = 0; i < current_size; i++) {
        if (strcmp(name, phone_book_array[i].name) == 0) {
            memset(phone_book_array[i].name, 0, MAX_NAME_LENGTH);
            memset(phone_book_array[i].phone_number, 0, MAX_PHONE_NUMBER_LENGTH);
            break;
        }
    }
    current_size--;
}

int main() {
    srand(time(NULL));

    // Insert some phone book entries
    insert_phone_book("John Doe", "123-4567");
    insert_phone_book("Jane Doe", "987-6543");
    insert_phone_book("Bob Smith", "456-7890");

    // Search the phone book
    search_phone_book("John Doe");

    // Delete a phone book entry
    delete_phone_book("Jane Doe");

    // Search the phone book again
    search_phone_book("Jane Doe");

    return 0;
}