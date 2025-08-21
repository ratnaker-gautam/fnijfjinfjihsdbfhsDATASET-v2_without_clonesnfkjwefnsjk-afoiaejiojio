//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define PHONE_BOOK_SIZE 1000
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20

typedef struct phone_book {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} phone_book;

phone_book phone_book_array[PHONE_BOOK_SIZE];
int phone_book_size = 0;

void insert_phone_book(char *name, char *phone_number) {
    if (phone_book_size == PHONE_BOOK_SIZE) {
        printf("Phone book is full! Cannot insert any more entries.\n");
        return;
    }

    strcpy(phone_book_array[phone_book_size].name, name);
    strcpy(phone_book_array[phone_book_size].phone_number, phone_number);
    phone_book_size++;

    printf("Phone book entry added: %s %s\n", name, phone_number);
}

void search_phone_book(char *name) {
    int i;
    for (i = 0; i < phone_book_size; i++) {
        if (strcmp(name, phone_book_array[i].name) == 0) {
            printf("Found phone number: %s\n", phone_book_array[i].phone_number);
            return;
        }
    }

    printf("Phone number not found\n");
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        char name[MAX_NAME_LENGTH];
        char phone_number[MAX_PHONE_NUMBER_LENGTH];
        int num = rand() % 10;

        switch (num) {
            case 0:
                strcpy(name, "John Doe");
                strcpy(phone_number, "555-1234");
                break;
            case 1:
                strcpy(name, "Jane Doe");
                strcpy(phone_number, "555-5678");
                break;
            case 2:
                strcpy(name, "Bob Smith");
                strcpy(phone_number, "555-9012");
                break;
            default:
                strcpy(name, "Unknown");
                strcpy(phone_number, "555-0000");
                break;
        }

        insert_phone_book(name, phone_number);
    }

    search_phone_book("John Doe");

    return 0;
}