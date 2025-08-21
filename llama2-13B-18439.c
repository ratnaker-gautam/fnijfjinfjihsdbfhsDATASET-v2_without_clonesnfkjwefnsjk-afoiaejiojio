//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <limits.h>

#define PHONE_BOOK_SIZE 1000
#define NAME_LEN 256
#define PHONE_LEN 32
#define ADDRESS_LEN 256

struct phone_book {
    char names[PHONE_BOOK_SIZE][NAME_LEN];
    char phones[PHONE_BOOK_SIZE][PHONE_LEN];
    char addresses[PHONE_BOOK_SIZE][ADDRESS_LEN];
};

void initialize_phone_book(struct phone_book *book) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        book->names[i][0] = '\0';
        book->phones[i][0] = '\0';
        book->addresses[i][0] = '\0';
    }
}

void add_contact(struct phone_book *book, char *name, char *phone, char *address) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strlen(book->names[i]) < NAME_LEN &&
                strlen(book->phones[i]) < PHONE_LEN &&
                strlen(book->addresses[i]) < ADDRESS_LEN) {
            strcpy(book->names[i], name);
            strcpy(book->phones[i], phone);
            strcpy(book->addresses[i], address);
            break;
        }
    }
}

void search_contact(struct phone_book *book, char *name) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(book->names[i], name) == 0) {
            printf("%s\n", book->phones[i]);
            break;
        }
    }
}

int main() {
    struct phone_book book;
    char name[NAME_LEN];
    char phone[PHONE_LEN];
    char address[ADDRESS_LEN];

    srand(time(NULL));

    initialize_phone_book(&book);

    for (int i = 0; i < 100; i++) {
        // Generate random names, phones, and addresses
        int j;
        for (j = 0; j < NAME_LEN; j++) {
            name[j] = 'a' + (rand() % 26);
        }
        for (j = 0; j < PHONE_LEN; j++) {
            phone[j] = '0' + (rand() % 10);
        }
        for (j = 0; j < ADDRESS_LEN; j++) {
            address[j] = 'a' + (rand() % 26);
        }

        add_contact(&book, name, phone, address);
    }

    search_contact(&book, "John");

    return 0;
}