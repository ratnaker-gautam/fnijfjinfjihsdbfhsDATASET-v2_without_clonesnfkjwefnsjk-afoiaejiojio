//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <utime.h>

#define PHONE_BOOK_SIZE (1024 * 1024)
#define PHONE_BOOK_NAME "phone_book.dat"

typedef struct phone_entry {
    char name[50];
    char number[20];
} phone_entry_t;

phone_entry_t phone_book[PHONE_BOOK_SIZE];
int phone_book_size = 0;

void add_phone(char *name, char *number) {
    if (phone_book_size >= PHONE_BOOK_SIZE) {
        printf("Phone book is full! Cannot add more entries.\n");
        return;
    }

    strcpy(phone_book[phone_book_size].name, name);
    strcpy(phone_book[phone_book_size].number, number);
    phone_book_size++;

    if (phone_book_size % 100 == 0) {
        printf("Phone book size: %d\n", phone_book_size);
    }
}

void look_up_phone(char *name) {
    int i;

    for (i = 0; i < phone_book_size; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            printf("Found phone number: %s\n", phone_book[i].number);
            return;
        }
    }

    printf("Phone number not found.\n");
}

int main() {
    char name[50];
    char number[20];

    // Initialize phone book
    for (int i = 0; i < PHONE_BOOK_SIZE; i++) {
        phone_book[i].name[0] = '\0';
        phone_book[i].number[0] = '\0';
    }

    // Add some phone numbers
    add_phone("John Doe", "555-1234");
    add_phone("Jane Doe", "555-5678");
    add_phone("Bob Smith", "555-9012");

    // Look up a phone number
    look_up_phone("John Doe");

    return 0;
}