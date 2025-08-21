//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100

struct phone_book {
    char name[50];
    char number[20];
};

int main() {
    struct phone_book phone_book[PHONE_BOOK_SIZE];
    int i;

    // Initialize the phone book with some random names and numbers
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        srand(time(NULL));
        strcpy(phone_book[i].name, "Random Name");
        sprintf(phone_book[i].number, "%d", (rand() % 100) + 1);
    }

    // Print the phone book
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%d. %s - %s\n", i + 1, phone_book[i].name, phone_book[i].number);
    }

    // Add a new entry to the phone book
    struct phone_book new_entry;
    printf("Enter a name: ");
    fgets(new_entry.name, 50, stdin);
    printf("Enter a number: ");
    scanf("%19s", new_entry.number);
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strcmp(phone_book[i].name, new_entry.name) == 0) {
            // If the name already exists, print an error message
            printf("Error: %s already exists in the phone book.\n", new_entry.name);
            break;
        }
    }
    if (i == PHONE_BOOK_SIZE) {
        // If the name does not exist, add it to the phone book
        strcpy(phone_book[i].name, new_entry.name);
        strcpy(phone_book[i].number, new_entry.number);
        printf("New entry added: %d. %s - %s\n", i + 1, new_entry.name, new_entry.number);
    }

    return 0;
}