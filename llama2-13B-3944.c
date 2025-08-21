//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100
#define PHONE_NUMBER_LENGTH 10
#define NAME_LENGTH 20

struct phone_book {
    char name[NAME_LENGTH];
    char phone_number[PHONE_NUMBER_LENGTH];
};

struct phone_book phone_book[PHONE_BOOK_SIZE];
int current_size = 0;

void add_phone(char *name, char *phone_number) {
    if (current_size == PHONE_BOOK_SIZE) {
        printf("Phone book is full, cannot add more entries\n");
        return;
    }

    strcpy(phone_book[current_size].name, name);
    strcpy(phone_book[current_size].phone_number, phone_number);
    current_size++;
}

void print_phone_book() {
    printf("Phone Book:\n");
    for (int i = 0; i < current_size; i++) {
        printf("%d. %s %s\n", i + 1, phone_book[i].name, phone_book[i].phone_number);
    }
}

int main() {
    srand(time(NULL));

    // Add some random phone numbers to the phone book
    for (int i = 0; i < 20; i++) {
        char name[NAME_LENGTH];
        char phone_number[PHONE_NUMBER_LENGTH];
        int num;

        // Generate a random name and phone number
        for (int j = 0; j < NAME_LENGTH; j++) {
            name[j] = 'A' + (rand() % 26);
        }
        for (int j = 0; j < PHONE_NUMBER_LENGTH; j++) {
            phone_number[j] = '0' + (rand() % 10);
        }

        add_phone(name, phone_number);
    }

    // Print the phone book
    print_phone_book();

    return 0;
}