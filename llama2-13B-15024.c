//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100

typedef struct {
    char name[50];
    char number[20];
} phone_entry_t;

phone_entry_t phone_book[PHONE_BOOK_SIZE];
int current_size = 0;

void add_entry(char *name, char *number) {
    if (current_size == PHONE_BOOK_SIZE) {
        printf("Phone book is full! Sorry, I can't add any more entries.\n");
        return;
    }

    strcpy(phone_book[current_size].name, name);
    strcpy(phone_book[current_size].number, number);
    current_size++;
}

void print_entry(int index) {
    printf("Name: %s\nNumber: %s\n", phone_book[index].name, phone_book[index].number);
}

int main() {
    srand(time(NULL));

    // Add some entries to the phone book
    add_entry("John Doe", "555-1234");
    add_entry("Jane Doe", "555-5678");
    add_entry("Bob Smith", "555-9012");

    // Print the phone book
    printf("Phone book contains %d entries:\n", current_size);
    for (int i = 0; i < current_size; i++) {
        print_entry(i);
    }

    // Randomly remove an entry
    int index = rand() % current_size;
    printf("Removed entry %d: %s %s\n", index, phone_book[index].name, phone_book[index].number);

    return 0;
}