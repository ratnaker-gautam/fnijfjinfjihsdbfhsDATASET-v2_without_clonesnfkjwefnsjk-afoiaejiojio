//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PHONE_BOOK_SIZE 100
#define PHONE_NUMBER_SIZE 10

typedef struct phone_entry {
    char name[50];
    char number[PHONE_NUMBER_SIZE];
} phone_entry;

phone_entry phone_book[PHONE_BOOK_SIZE];
int phone_book_size = 0;

void add_phone(char *name, char *number) {
    int i = 0;
    for (i = 0; i < phone_book_size; i++) {
        if (strcmp(phone_book[i].name, name) > 0) {
            break;
        }
    }
    if (i == phone_book_size) {
        printf("Phone book is full, cannot add more entries\n");
        return;
    }
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].number, number);
    phone_book_size++;
}

void remove_phone(char *name) {
    int i = 0;
    for (i = 0; i < phone_book_size; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            break;
        }
    }
    if (i == phone_book_size) {
        printf("Phone number not found\n");
        return;
    }
    memmove(&phone_book[i], &phone_book[i + 1], (phone_book_size - i - 1) * sizeof(phone_entry));
    phone_book_size--;
}

void print_phone_book() {
    int i = 0;
    for (i = 0; i < phone_book_size; i++) {
        printf("%d. %s %s\n", i + 1, phone_book[i].name, phone_book[i].number);
    }
}

int main() {
    add_phone("John Doe", "555-1234");
    add_phone("Jane Doe", "555-5678");
    remove_phone("Jane Doe");
    print_phone_book();
    return 0;
}