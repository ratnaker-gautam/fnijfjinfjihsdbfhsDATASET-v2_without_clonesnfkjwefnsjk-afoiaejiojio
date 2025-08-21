//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100
#define NAME_LENGTH 20
#define PHONE_NUMBER_LENGTH 10

typedef struct phone_book {
    char name[NAME_LENGTH];
    char phone_number[PHONE_NUMBER_LENGTH];
} phone_book;

phone_book phone_book_array[PHONE_BOOK_SIZE];
int current_size = 0;

void add_to_phone_book(char *name, char *phone_number) {
    if (current_size == PHONE_BOOK_SIZE) {
        printf("Phone book is full! Please delete some entries before adding more.\n");
        return;
    }

    strcpy(phone_book_array[current_size].name, name);
    strcpy(phone_book_array[current_size].phone_number, phone_number);
    current_size++;
}

void print_phone_book() {
    printf("Phone Book:\n");
    for (int i = 0; i < current_size; i++) {
        printf("%d. %s %s\n", i + 1, phone_book_array[i].name, phone_book_array[i].phone_number);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        char name[NAME_LENGTH];
        char phone_number[PHONE_NUMBER_LENGTH];
        int num = rand() % 100;

        // Generate a random name and phone number
        for (int j = 0; j < NAME_LENGTH; j++) {
            name[j] = 'a' + (rand() % 26);
        }
        for (int j = 0; j < PHONE_NUMBER_LENGTH; j++) {
            phone_number[j] = '0' + (rand() % 10);
        }

        add_to_phone_book(name, phone_number);
    }

    print_phone_book();

    return 0;
}