//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 1000
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20

struct phone_book {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
};

int main() {
    // Initialize phone book with 1000 empty slots
    struct phone_book phone_book[PHONE_BOOK_SIZE];
    for (int i = 0; i < PHONE_BOOK_SIZE; i++) {
        phone_book[i].name[0] = '\0';
        phone_book[i].phone_number[0] = '\0';
    }

    // Generate random names and phone numbers
    srand(time(NULL));
    for (int i = 0; i < PHONE_BOOK_SIZE; i++) {
        char name[MAX_NAME_LENGTH];
        char phone_number[MAX_PHONE_NUMBER_LENGTH];

        // Generate a random name
        for (int j = 0; j < MAX_NAME_LENGTH; j++) {
            name[j] = 'a' + (rand() % 26);
        }

        // Generate a random phone number
        for (int j = 0; j < MAX_PHONE_NUMBER_LENGTH; j++) {
            phone_number[j] = '0' + (rand() % 10);
        }

        // Add the name and phone number to the phone book
        strcpy(phone_book[i].name, name);
        strcpy(phone_book[i].phone_number, phone_number);
    }

    // Print the phone book
    for (int i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%d: %s %s\n", i, phone_book[i].name, phone_book[i].phone_number);
    }

    return 0;
}