//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PHONE_BOOK_SIZE 100
#define PHONE_NUMBER_LENGTH 10

typedef struct phone_book {
    char name[50];
    char phone_number[PHONE_NUMBER_LENGTH];
} phone_book;

phone_book phone_book_array[PHONE_BOOK_SIZE];
int phone_book_count = 0;

void add_phone_book_entry(char *name, char *phone_number) {
    int i;

    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book_array[i].name, name) != 0) {
            break;
        }
    }

    if (i == PHONE_BOOK_SIZE) {
        printf("Error: Phone book is full.\n");
        return;
    }

    strcpy(phone_book_array[i].name, name);
    strcpy(phone_book_array[i].phone_number, phone_number);
    phone_book_count++;
}

void print_phone_book() {
    int i;

    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%d. %s %s\n", i + 1, phone_book_array[i].name, phone_book_array[i].phone_number);
    }
}

int main() {
    char name[50];
    char phone_number[PHONE_NUMBER_LENGTH];

    printf("Welcome to the retro phone book program!\n");

    add_phone_book_entry("John Doe", "555-1234");
    add_phone_book_entry("Jane Doe", "555-5678");
    add_phone_book_entry("Bob Smith", "555-9012");

    print_phone_book();

    return 0;
}