//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define PHONE_BOOK_SIZE 100
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20

typedef struct phone_book {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} phone_book;

phone_book phone_book_array[PHONE_BOOK_SIZE];
int current_size = 0;

void add_contact(char *name, char *phone_number);
void search_contact(char *name);
void delete_contact(int index);

int main() {
    char input[100];
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];

    while (1) {
        printf("Phone Book Management System\n");
        printf("=================================\n");

        // Add Contact
        printf("Add Contact (Enter 'A' to add a new contact): ");
        fgets(input, 100, stdin);
        if (strcmp(input, "A") == 0) {
            add_contact(name, phone_number);
        }

        // Search Contact
        printf("Search Contact (Enter 'S' to search for a contact): ");
        fgets(input, 100, stdin);
        if (strcmp(input, "S") == 0) {
            search_contact(name);
        }

        // Delete Contact
        printf("Delete Contact (Enter 'D' to delete a contact): ");
        fgets(input, 100, stdin);
        if (strcmp(input, "D") == 0) {
            int index = current_size - 1;
            delete_contact(index);
        }

        // Display Contacts
        printf("Current Contacts:\n");
        for (int i = 0; i < current_size; i++) {
            printf("%d. %s %s\n", i + 1, phone_book_array[i].name, phone_book_array[i].phone_number);
        }

        // Ask user to continue
        printf("Continue (Enter 'C' to continue, 'Q' to quit): ");
        fgets(input, 100, stdin);
        if (strcmp(input, "Q") == 0) {
            break;
        }
    }

    return 0;
}

void add_contact(char *name, char *phone_number) {
    if (current_size == PHONE_BOOK_SIZE) {
        printf("Phone book is full, cannot add any more contacts.\n");
        return;
    }

    strcpy(phone_book_array[current_size].name, name);
    strcpy(phone_book_array[current_size].phone_number, phone_number);
    current_size++;

    printf("Contact added successfully.\n");
}

void search_contact(char *name) {
    int i;
    for (i = 0; i < current_size; i++) {
        if (strcmp(name, phone_book_array[i].name) == 0) {
            printf("Found contact: %s %s\n", phone_book_array[i].name, phone_book_array[i].phone_number);
            break;
        }
    }

    if (i == current_size) {
        printf("No contact found with name %s\n", name);
    }
}

void delete_contact(int index) {
    if (index < 0 || index >= current_size) {
        printf("Invalid index, cannot delete any contact\n");
        return;
    }

    strcpy(phone_book_array[index].name, "");
    strcpy(phone_book_array[index].phone_number, "");

    current_size--;

    printf("Contact deleted successfully.\n");
}