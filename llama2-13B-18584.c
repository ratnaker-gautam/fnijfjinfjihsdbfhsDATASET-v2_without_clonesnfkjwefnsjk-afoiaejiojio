//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <math.h>

#define PHONE_BOOK_MAX_NAME_LENGTH 256
#define PHONE_BOOK_MAX_NUMBER_LENGTH 32
#define PHONE_BOOK_MAX_ENTRIES 1000

typedef struct {
    char name[PHONE_BOOK_MAX_NAME_LENGTH];
    char number[PHONE_BOOK_MAX_NUMBER_LENGTH];
} phone_book_entry_t;

phone_book_entry_t phone_book[PHONE_BOOK_MAX_ENTRIES];
int phone_book_size = 0;

void add_entry(char *name, char *number) {
    if (phone_book_size == PHONE_BOOK_MAX_ENTRIES) {
        printf("Phone book is full! Cannot add any more entries.\n");
        return;
    }

    strcpy(phone_book[phone_book_size].name, name);
    strcpy(phone_book[phone_book_size].number, number);
    phone_book_size++;
}

void print_entries() {
    printf("Phone book contents:\n");
    for (int i = 0; i < phone_book_size; i++) {
        printf("Name: %s\tNumber: %s\n", phone_book[i].name, phone_book[i].number);
    }
}

int main() {
    srand(time(NULL));

    // Generate some random phone book entries
    for (int i = 0; i < 10; i++) {
        char name[PHONE_BOOK_MAX_NAME_LENGTH];
        char number[PHONE_BOOK_MAX_NUMBER_LENGTH];
        int name_len = rand() % PHONE_BOOK_MAX_NAME_LENGTH;
        int number_len = rand() % PHONE_BOOK_MAX_NUMBER_LENGTH;
        for (int j = 0; j < name_len; j++) {
            name[j] = 'a' + (rand() % 26);
        }
        for (int j = 0; j < number_len; j++) {
            number[j] = '0' + (rand() % 10);
        }
        add_entry(name, number);
    }

    print_entries();

    return 0;
}