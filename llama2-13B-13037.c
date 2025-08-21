//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100

typedef struct phone_entry {
    char name[50];
    char number[20];
} phone_entry_t;

phone_entry_t phone_book[PHONE_BOOK_SIZE];
int phone_book_size = 0;

void add_phone(char *name, char *number) {
    if (phone_book_size == PHONE_BOOK_SIZE) {
        printf("Phone book is full! Sorry, cannot add any more entries.\n");
        return;
    }

    strcpy(phone_book[phone_book_size].name, name);
    strcpy(phone_book[phone_book_size].number, number);
    phone_book_size++;

    printf("Added phone entry: %s %s\n", name, number);
}

void print_phone_book() {
    int i;
    for (i = 0; i < phone_book_size; i++) {
        printf("%d: %s %s\n", i, phone_book[i].name, phone_book[i].number);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        char name[50];
        char number[20];

        // Generate random names and numbers
        for (int j = 0; j < 50; j++) {
            name[j] = 'a' + (rand() % 26);
        }

        for (int j = 0; j < 20; j++) {
            number[j] = '0' + (rand() % 10);
        }

        add_phone(name, number);
    }

    print_phone_book();

    return 0;
}