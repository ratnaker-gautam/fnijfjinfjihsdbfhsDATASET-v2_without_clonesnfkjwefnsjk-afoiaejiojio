//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define PHONE_BOOK_SIZE 100
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} phone_entry;

phone_entry phone_book[PHONE_BOOK_SIZE];
int phone_book_size = 0;

void insert_phone_book(char *name, char *phone_number) {
    if (phone_book_size == PHONE_BOOK_SIZE) {
        printf("Phone book is full! Please delete some entries before inserting more.\n");
        return;
    }

    strcpy(phone_book[phone_book_size].name, name);
    strcpy(phone_book[phone_book_size].phone_number, phone_number);
    phone_book_size++;

    printf("Phone book entry added: %s %s\n", name, phone_number);
}

void delete_phone_book(int index) {
    if (index < 0 || index >= phone_book_size) {
        printf("Invalid index! Please enter a valid index between 0 and %d\n", phone_book_size - 1);
        return;
    }

    strcpy(phone_book[index].name, "Deleted entry");
    strcpy(phone_book[index].phone_number, "N/A");

    printf("Phone book entry deleted at index %d\n", index);
}

void search_phone_book(char *name) {
    int i;

    for (i = 0; i < phone_book_size; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            printf("Found entry: %s %s\n", name, phone_book[i].phone_number);
            return;
        }
    }

    printf("No entry found with name %s\n", name);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        char name[MAX_NAME_LENGTH];
        char phone_number[MAX_PHONE_NUMBER_LENGTH];

        // Generate random names and phone numbers
        for (int j = 0; j < MAX_NAME_LENGTH; j++) {
            name[j] = 'A' + (rand() % 26);
        }

        for (int j = 0; j < MAX_PHONE_NUMBER_LENGTH; j++) {
            phone_number[j] = '0' + (rand() % 10);
        }

        insert_phone_book(name, phone_number);
    }

    search_phone_book("Alice");
    search_phone_book("Bob");

    delete_phone_book(1);

    search_phone_book("Alice");

    return 0;
}