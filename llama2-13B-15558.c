//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100
#define PHONE_NUMBER_SIZE 10

typedef struct phone_entry {
    char name[50];
    char phone_number[PHONE_NUMBER_SIZE];
} phone_entry_t;

phone_entry_t phone_book[PHONE_BOOK_SIZE];
int phone_book_size = 0;

void add_phone_entry(char *name, char *phone_number) {
    if (phone_book_size == PHONE_BOOK_SIZE) {
        printf("Phone book is full! Please delete some entries first.\n");
        return;
    }

    strcpy(phone_book[phone_book_size].name, name);
    strcpy(phone_book[phone_book_size].phone_number, phone_number);
    phone_book_size++;
}

void delete_phone_entry(int index) {
    if (index < 0 || index >= phone_book_size) {
        printf("Invalid index\n");
        return;
    }

    strcpy(phone_book[index].name, "DELETED");
    strcpy(phone_book[index].phone_number, "DELETED");
}

void print_phone_book() {
    int i;
    for (i = 0; i < phone_book_size; i++) {
        printf("%d: %s %s\n", i, phone_book[i].name, phone_book[i].phone_number);
    }
}

int main() {
    srand(time(NULL));

    add_phone_entry("John Doe", "555-1234");
    add_phone_entry("Jane Doe", "555-5678");
    add_phone_entry("Bob Smith", "555-9012");

    delete_phone_entry(1);

    print_phone_book();

    return 0;
}