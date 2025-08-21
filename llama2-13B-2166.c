//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100

// Structure to store a phone number and its corresponding name
struct phone_entry {
    char name[50];
    char number[20];
};

// Function to read phone numbers and names from the user
void get_phone_numbers(struct phone_entry *phone_book) {
    int i = 0;
    char name[50];
    char number[20];

    printf("Welcome to the Phone Book!\n");

    while (i < PHONE_BOOK_SIZE) {
        printf("Enter name: ");
        fgets(name, 50, stdin);
        printf("Enter number: ");
        fgets(number, 20, stdin);

        strcpy(phone_book[i].name, name);
        strcpy(phone_book[i].number, number);

        i++;
    }
}

// Function to search for a phone number in the phone book
struct phone_entry *search_phone_number(struct phone_entry phone_book[], int size, char number[]) {
    int i = 0;

    for (i = 0; i < size; i++) {
        if (strcmp(phone_book[i].number, number) == 0) {
            return &phone_book[i];
        }
    }

    return NULL;
}

// Function to add a new phone number to the phone book
void add_phone_number(struct phone_entry phone_book[], int size, char number[]) {
    int i = 0;

    for (i = 0; i < size; i++) {
        if (strcmp(phone_book[i].number, number) == 0) {
            break;
        }
    }

    if (i == size) {
        printf("Phone number already exists in the phone book!\n");
        return;
    }

    strcpy(phone_book[i].number, number);
    strcpy(phone_book[i].name, "Unknown");
}

int main() {
    struct phone_entry phone_book[PHONE_BOOK_SIZE];
    int size = 0;

    get_phone_numbers(phone_book);

    while (1) {
        printf("Phone Book:\n");

        for (int i = 0; i < size; i++) {
            printf("%d) %s\n", i + 1, phone_book[i].name);
        }

        printf("Enter a number to search or 'q' to quit: ");
        char number[20];
        fgets(number, 20, stdin);

        struct phone_entry *found = search_phone_number(phone_book, size, number);

        if (found == NULL) {
            printf("Phone number not found.\n");
        } else {
            printf("Found phone number %s\n", found->number);
        }

        if (strcmp(number, "q") == 0) {
            break;
        }

        add_phone_number(phone_book, size, number);
    }

    return 0;
}