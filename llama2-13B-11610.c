//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define PHONE_BOOK_SIZE 1000
#define PHONE_NUMBER_LEN 20

struct phone_book {
    char name[50];
    char phone_number[PHONE_NUMBER_LEN];
};

struct phone_book phone_book[PHONE_BOOK_SIZE];
int size = 0;

void add_phone(char *name, char *phone_number) {
    if (size == PHONE_BOOK_SIZE) {
        printf("Phone book is full, cannot add more entries\n");
        return;
    }

    strcpy(phone_book[size].name, name);
    strcpy(phone_book[size].phone_number, phone_number);
    size++;
}

void search_phone(char *name) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            printf("Found phone number: %s\n", phone_book[i].phone_number);
            return;
        }
    }
    printf("Phone number not found\n");
}

int main() {
    char name[50];
    char phone_number[PHONE_NUMBER_LEN];

    // Test cases
    add_phone("John Doe", "555-1234");
    add_phone("Jane Doe", "555-5678");
    add_phone("Bob Smith", "555-9012");

    search_phone("John Doe");
    search_phone("Jane Doe");
    search_phone("Bob Smith");

    return 0;
}