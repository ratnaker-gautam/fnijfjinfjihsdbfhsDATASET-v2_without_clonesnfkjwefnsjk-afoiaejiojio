//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100
#define PHONE_NUMBER_LEN 10

typedef struct phone_book {
    char name[50];
    char phone_number[PHONE_NUMBER_LEN];
} phone_book_t;

phone_book_t phone_book[PHONE_BOOK_SIZE];
int phone_book_size = 0;

void add_phone_book(char *name, char *phone_number) {
    if (phone_book_size == PHONE_BOOK_SIZE) {
        printf("Phone book is full, cannot add more entries.\n");
        return;
    }

    strcpy(phone_book[phone_book_size].name, name);
    strcpy(phone_book[phone_book_size].phone_number, phone_number);
    phone_book_size++;
}

void delete_phone_book(char *name) {
    int i = 0;
    for (i = 0; i < phone_book_size; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            break;
        }
    }

    if (i != phone_book_size) {
        memset(&phone_book[i], 0, sizeof(phone_book_t));
        phone_book_size--;
    } else {
        printf("No such phone number in the phone book.\n");
    }
}

void search_phone_book(char *name) {
    int i = 0;
    for (i = 0; i < phone_book_size; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            printf("%s: %s\n", name, phone_book[i].phone_number);
            return;
        }
    }

    printf("No such phone number in the phone book.\n");
}

int main() {
    srand(time(NULL));

    add_phone_book("John Doe", "555-1234");
    add_phone_book("Jane Doe", "555-5678");
    add_phone_book("Bob Smith", "555-9012");

    delete_phone_book("Jane Doe");

    search_phone_book("John Doe");

    return 0;
}