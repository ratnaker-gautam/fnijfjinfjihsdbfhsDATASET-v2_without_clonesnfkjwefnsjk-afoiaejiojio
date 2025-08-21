//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100
#define NAME_LENGTH 20
#define PHONE_NUMBER_LENGTH 10

typedef struct {
    char name[NAME_LENGTH];
    char phone_number[PHONE_NUMBER_LENGTH];
} phone_book_entry_t;

phone_book_entry_t phone_book[PHONE_BOOK_SIZE];
int current_size = 0;

void add_entry(char *name, char *phone_number) {
    if (current_size == PHONE_BOOK_SIZE) {
        printf("Phone book is full! Please delete some entries first.\n");
        return;
    }
    strcpy(phone_book[current_size].name, name);
    strcpy(phone_book[current_size].phone_number, phone_number);
    current_size++;
}

void delete_entry(int index) {
    if (index < 0 || index >= current_size) {
        printf("Invalid index\n");
        return;
    }
    memset(phone_book[index].name, 0, NAME_LENGTH);
    memset(phone_book[index].phone_number, 0, PHONE_NUMBER_LENGTH);
    current_size--;
}

void print_entry(int index) {
    printf("Name: %s\nPhone number: %s\n", phone_book[index].name, phone_book[index].phone_number);
}

int main() {
    srand(time(NULL));

    // Add some entries
    add_entry("John Doe", "123-4567");
    add_entry("Jane Doe", "987-6543");
    add_entry("Bob Smith", "567-8901");

    // Delete some entries
    delete_entry(1);
    delete_entry(2);

    // Print the remaining entries
    for (int i = 0; i < current_size; i++) {
        print_entry(i);
    }

    return 0;
}