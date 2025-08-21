//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PHONE_BOOK_SIZE 100
#define PHONE_NUMBER_SIZE 10

typedef struct phone_book {
    char name[50];
    char phone_number[PHONE_NUMBER_SIZE];
} phone_book;

phone_book phone_book_array[PHONE_BOOK_SIZE];
int phone_book_count = 0;

void add_phone_book(char *name, char *phone_number) {
    if (phone_book_count >= PHONE_BOOK_SIZE) {
        printf("Error: Phone book is full. Please delete some entries before adding more.\n");
        return;
    }
    strcpy(phone_book_array[phone_book_count].name, name);
    strcpy(phone_book_array[phone_book_count].phone_number, phone_number);
    phone_book_count++;
}

void delete_phone_book(int index) {
    if (index >= phone_book_count) {
        printf("Error: Invalid index. Please try again.\n");
        return;
    }
    memset(phone_book_array[index].name, 0, 50);
    memset(phone_book_array[index].phone_number, 0, PHONE_NUMBER_SIZE);
    phone_book_count--;
}

void display_phone_book() {
    printf("Phone Book:\n");
    for (int i = 0; i < phone_book_count; i++) {
        printf("Name: %s\nPhone Number: %s\n", phone_book_array[i].name, phone_book_array[i].phone_number);
    }
}

int main() {
    add_phone_book("John Doe", "555-1234");
    add_phone_book("Jane Doe", "555-5678");
    display_phone_book();
    delete_phone_book(0);
    display_phone_book();
    return 0;
}