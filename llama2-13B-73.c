//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define PHONE_BOOK_SIZE 1000
#define PHONE_NUMBER_SIZE 20

typedef struct phone_book {
    char name[PHONE_NUMBER_SIZE];
    char phone_number[PHONE_NUMBER_SIZE];
} phone_book;

phone_book phone_book_array[PHONE_BOOK_SIZE];
int phone_book_count = 0;

void add_phone_book(char *name, char *phone_number) {
    if (phone_book_count >= PHONE_BOOK_SIZE) {
        printf("Error: Phone book is full. Please delete some entries before adding new ones.\n");
        return;
    }

    strcpy(phone_book_array[phone_book_count].name, name);
    strcpy(phone_book_array[phone_book_count].phone_number, phone_number);

    phone_book_count++;
}

void delete_phone_book(char *name) {
    int i;

    for (i = 0; i < phone_book_count; i++) {
        if (strcmp(phone_book_array[i].name, name) == 0) {
            break;
        }
    }

    if (i < phone_book_count) {
        for (int j = i; j < phone_book_count - 1; j++) {
            strcpy(phone_book_array[j].name, phone_book_array[j + 1].name);
            strcpy(phone_book_array[j].phone_number, phone_book_array[j + 1].phone_number);
        }

        phone_book_count--;
    }
}

void print_phone_book() {
    int i;

    for (i = 0; i < phone_book_count; i++) {
        printf("%s %s\n", phone_book_array[i].name, phone_book_array[i].phone_number);
    }
}

int main() {
    add_phone_book("John Doe", "555-1234");
    add_phone_book("Jane Doe", "555-5678");
    add_phone_book("Bob Smith", "555-9012");
    delete_phone_book("John Doe");
    print_phone_book();

    return 0;
}