//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define PHONE_BOOK_SIZE 100

struct phone_book {
    char name[50];
    char number[20];
};

int main() {
    struct phone_book phone_book[PHONE_BOOK_SIZE];
    int i, j, random_num;

    // Initialize phone book with random names and numbers
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        srand(time(NULL));
        strcpy(phone_book[i].name, "Random Name ");
        for (j = 0; j < 20; j++) {
            phone_book[i].number[j] = 'A' + (rand() % 26);
        }
    }

    // Display phone book
    printf("Phone Book:\n");
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("Name: %s\n", phone_book[i].name);
        printf("Number: %s\n", phone_book[i].number);
    }

    // Add a new entry to the phone book
    printf("Enter name: ");
    scanf("%s", phone_book[PHONE_BOOK_SIZE].name);
    printf("Enter number: ");
    scanf("%s", phone_book[PHONE_BOOK_SIZE].number);
    printf("New entry added: %s %s\n", phone_book[PHONE_BOOK_SIZE].name, phone_book[PHONE_BOOK_SIZE].number);

    // Remove an entry from the phone book
    printf("Enter index of entry to remove: ");
    scanf("%d", &random_num);
    if (random_num < PHONE_BOOK_SIZE) {
        strcpy(phone_book[random_num].name, "Deleted Entry");
        strcpy(phone_book[random_num].number, "N/A");
        printf("Entry removed: %s %s\n", phone_book[random_num].name, phone_book[random_num].number);
    } else {
        printf("Invalid index\n");
    }

    // Search for an entry in the phone book
    printf("Enter name to search: ");
    scanf("%s", phone_book[0].name);
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].name, phone_book[0].name) == 0) {
            printf("Found: %s %s\n", phone_book[i].name, phone_book[i].number);
            break;
        }
    }

    return 0;
}