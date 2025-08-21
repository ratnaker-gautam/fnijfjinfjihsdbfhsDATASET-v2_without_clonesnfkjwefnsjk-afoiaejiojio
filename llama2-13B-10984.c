//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100
#define NAME_MAX_LEN 50
#define PHONE_MAX_LEN 20

typedef struct phone_book {
    char name[NAME_MAX_LEN];
    char phone[PHONE_MAX_LEN];
} phone_book;

phone_book phone_book_array[PHONE_BOOK_SIZE];
int phone_book_size = 0;

void add_phone(phone_book *phone_book, char *name, char *phone) {
    if (phone_book_size == PHONE_BOOK_SIZE) {
        printf("Phone book is full, cannot add more entries\n");
        return;
    }

    strcpy(phone_book[phone_book_size].name, name);
    strcpy(phone_book[phone_book_size].phone, phone);
    phone_book_size++;
}

void search_phone(phone_book *phone_book, char *name) {
    int i;
    for (i = 0; i < phone_book_size; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            printf("Found phone number for %s is %s\n", name, phone_book[i].phone);
            return;
        }
    }
    printf("No phone number found for %s\n", name);
}

int main() {
    srand(time(NULL));

    // Add some phone book entries
    add_phone(phone_book_array, "John Doe", "555-1234");
    add_phone(phone_book_array, "Jane Doe", "555-5678");
    add_phone(phone_book_array, "Bob Smith", "555-9012");

    // Search for a phone number
    search_phone(phone_book_array, "Jane Doe");

    return 0;
}