//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100
#define PHONE_NUMBER_SIZE 20

typedef struct phone_book {
    char name[PHONE_BOOK_SIZE];
    char phone_number[PHONE_NUMBER_SIZE];
} phone_book;

phone_book phone_book_array[PHONE_BOOK_SIZE];

void init_phone_book();
void add_contact(char *name, char *phone_number);
void print_phone_book();

int main() {
    init_phone_book();

    char name[] = "John";
    char phone_number[] = "555-1234";
    add_contact(name, phone_number);

    print_phone_book();

    return 0;
}

void init_phone_book() {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        phone_book_array[i].name[0] = '\0';
        phone_book_array[i].phone_number[0] = '\0';
    }
}

void add_contact(char *name, char *phone_number) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book_array[i].name, name) == 0) {
            strcpy(phone_book_array[i].phone_number, phone_number);
            break;
        }
    }
    if (i == PHONE_BOOK_SIZE) {
        printf("Contact already exists in phone book.\n");
    }
}

void print_phone_book() {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%s %s\n", phone_book_array[i].name, phone_book_array[i].phone_number);
    }
}