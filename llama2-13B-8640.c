//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100
#define PHONE_NUMBER_LEN 10
#define NAME_LEN 20

typedef struct phone_entry {
    char name[NAME_LEN];
    char phone_number[PHONE_NUMBER_LEN];
} phone_entry_t;

phone_entry_t phone_book[PHONE_BOOK_SIZE];
int current_size = 0;

void insert_phone(char *name, char *phone_number);
void search_phone(char *name);
void display_phone_book();

int main() {
    insert_phone("John Doe", "555-1234");
    insert_phone("Jane Doe", "555-5678");
    insert_phone("Bob Smith", "555-9012");
    search_phone("John Doe");
    display_phone_book();
    return 0;
}

void insert_phone(char *name, char *phone_number) {
    int i;
    for (i = 0; i < current_size; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            printf("Phone number %s already exists in the book.\n", phone_number);
            return;
        }
    }
    if (current_size == PHONE_BOOK_SIZE) {
        printf("Phone book is full. Cannot insert any more entries.\n");
        return;
    }
    strcpy(phone_book[current_size].name, name);
    strcpy(phone_book[current_size].phone_number, phone_number);
    current_size++;
}

void search_phone(char *name) {
    int i;
    for (i = 0; i < current_size; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            printf("Found phone number %s.\n", phone_book[i].phone_number);
            return;
        }
    }
    printf("Phone number %s not found in the book.\n", name);
}

void display_phone_book() {
    int i;
    for (i = 0; i < current_size; i++) {
        printf("%d. %s %s\n", i + 1, phone_book[i].name, phone_book[i].phone_number);
    }
}