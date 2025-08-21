//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100
#define PHONE_NUMBER_LENGTH 10

typedef struct phone_book {
    char name[50];
    char phone_number[PHONE_NUMBER_LENGTH];
} phone_book;

phone_book phone_book_array[PHONE_BOOK_SIZE];

int main() {
    int i, j;
    char search_name[50];
    char search_phone_number[PHONE_NUMBER_LENGTH];

    // Initialize phone book array
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        phone_book_array[i].name[0] = '\0';
        phone_book_array[i].phone_number[0] = '\0';
    }

    // Print heading
    printf("Phone Book\n");

    // Add entries to phone book
    printf("Enter name: ");
    scanf("%s", search_name);
    printf("Enter phone number: ");
    scanf("%s", search_phone_number);
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book_array[i].name, search_name) == 0) {
            strcpy(phone_book_array[i].phone_number, search_phone_number);
            break;
        }
    }
    if (i == PHONE_BOOK_SIZE) {
        printf("No such name in phone book.\n");
    }

    // Search phone book
    printf("Searching for: %s\n", search_name);
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book_array[i].name, search_name) == 0) {
            printf("%s\n", phone_book_array[i].phone_number);
        }
    }

    // Remove entries from phone book
    printf("Remove entry: ");
    scanf("%s", search_name);
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book_array[i].name, search_name) == 0) {
            phone_book_array[i].name[0] = '\0';
            phone_book_array[i].phone_number[0] = '\0';
            break;
        }
    }

    // Print phone book
    printf("Phone Book\n");
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%s %s\n", phone_book_array[i].name, phone_book_array[i].phone_number);
    }

    return 0;
}