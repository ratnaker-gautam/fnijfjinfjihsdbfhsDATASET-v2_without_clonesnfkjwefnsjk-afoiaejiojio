//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 1000
#define PHONE_NUMBER_LENGTH 10

struct phone_book {
    char name[50];
    char phone_number[PHONE_NUMBER_LENGTH];
};

int main() {
    struct phone_book phone_book[PHONE_BOOK_SIZE];
    int i, j, k;
    char name[50], phone_number[PHONE_NUMBER_LENGTH];
    clock_t start, end;

    // Initialize phone book
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        phone_book[i].name[0] = '\0';
        phone_book[i].phone_number[0] = '\0';
    }

    // Generate random phone numbers and names
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        srand(time(NULL));
        for (j = 0; j < PHONE_NUMBER_LENGTH; j++) {
            phone_book[i].phone_number[j] = '0' + (rand() % 10);
        }
        for (j = 0; j < 50; j++) {
            name[j] = 'a' + (rand() % 26);
        }
        strcpy(phone_book[i].name, name);
    }

    // Print phone book
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%s: %s\n", phone_book[i].name, phone_book[i].phone_number);
    }

    // Calculate statistics
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        for (j = 0; j < PHONE_NUMBER_LENGTH; j++) {
            k = phone_book[i].phone_number[j] - '0';
            if (k >= 0 && k < 10) {
                phone_book[i].phone_number[j] = '0' + k;
            }
        }
    }

    // Print statistics
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        for (j = 0; j < PHONE_NUMBER_LENGTH; j++) {
            printf("%c", phone_book[i].phone_number[j]);
        }
        printf("\n");
    }

    return 0;
}