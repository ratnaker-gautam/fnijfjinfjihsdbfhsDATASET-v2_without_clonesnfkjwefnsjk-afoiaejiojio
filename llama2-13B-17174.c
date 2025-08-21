//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define PHONE_BOOK_SIZE 1000
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20

struct phone_book {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
};

int main() {
    struct phone_book phone_book[PHONE_BOOK_SIZE];
    int i, j, k;
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];

    // Initialize phone book with random names and phone numbers
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        srand(time(NULL));
        strcpy(phone_book[i].name, "Random Name ");
        strcpy(phone_book[i].phone_number, "Random Number ");
        phone_book[i].name[rand() % MAX_NAME_LENGTH] = 'A' + (rand() % 26);
        phone_book[i].phone_number[rand() % MAX_PHONE_NUMBER_LENGTH] = '0' + (rand() % 10);
    }

    // Search function
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("Enter name or phone number to search: ");
        fgets(name, MAX_NAME_LENGTH, stdin);
        for (j = 0; j < PHONE_BOOK_SIZE; j++) {
            if (strcmp(name, phone_book[j].name) == 0 ||
                    strcmp(name, phone_book[j].phone_number) == 0) {
                printf("Found %s or %s at position %d\n", name, name, j);
                break;
            }
        }
        if (j == PHONE_BOOK_SIZE) {
            printf("Not found\n");
        }
    }

    // Sort function
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        for (j = i + 1; j < PHONE_BOOK_SIZE; j++) {
            if (strcmp(phone_book[i].name, phone_book[j].name) > 0) {
                struct phone_book temp = phone_book[i];
                phone_book[i] = phone_book[j];
                phone_book[j] = temp;
            }
        }
    }

    // Display function
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%d. %s %s\n", i + 1, phone_book[i].name, phone_book[i].phone_number);
    }

    return 0;
}