//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100

typedef struct phone_book {
    char name[50];
    char number[20];
} phone_book;

phone_book phone_book_array[PHONE_BOOK_SIZE];

void init_phone_book() {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        srand(time(NULL));
        strcpy(phone_book_array[i].name, "Random Name");
        strcpy(phone_book_array[i].number, "0123456789");
    }
}

void add_contact(char *name, char *number) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book_array[i].name, name) != 0) {
            break;
        }
    }
    if (i == PHONE_BOOK_SIZE) {
        printf("Phone book is full! :O\n");
        return;
    }
    strcpy(phone_book_array[i].name, name);
    strcpy(phone_book_array[i].number, number);
}

void print_phone_book() {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%d. %s %s\n", i + 1, phone_book_array[i].name, phone_book_array[i].number);
    }
}

int main() {
    init_phone_book();
    add_contact("Alice", "123456789");
    add_contact("Bob", "9876543210");
    print_phone_book();
    return 0;
}