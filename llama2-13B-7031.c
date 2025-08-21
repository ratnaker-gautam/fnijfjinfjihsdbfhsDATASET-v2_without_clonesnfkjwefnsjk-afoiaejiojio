//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to store a phone number and its corresponding name
struct phone_entry {
    char name[50];
    char number[20];
};

// Function to print a message when the program starts
void greet() {
    printf("Welcome to my phone book! \n");
}

// Function to insert a new phone number and name into the phone book
void insert_entry(struct phone_entry *phone_book, int num_entries, char *name, char *number) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            printf("This name already exists in the phone book! Please enter a unique name.\n");
            return;
        }
    }
    strcpy(phone_book[num_entries].name, name);
    strcpy(phone_book[num_entries].number, number);
    num_entries++;
}

// Function to search for a phone number in the phone book
struct phone_entry *search_entry(struct phone_entry *phone_book, int num_entries, char *number) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(phone_book[i].number, number) == 0) {
            return &phone_book[i];
        }
    }
    return NULL;
}

// Function to delete a phone number and name from the phone book
void delete_entry(struct phone_entry *phone_book, int num_entries, char *name) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            // If the current entry is the one to be deleted, shift the remaining entries over
            if (i < num_entries - 1) {
                strcpy(phone_book[i].name, phone_book[i + 1].name);
                strcpy(phone_book[i].number, phone_book[i + 1].number);
            }
            num_entries--;
            break;
        }
    }
}

int main() {
    // Initialize the phone book with 5 empty slots
    struct phone_entry phone_book[5];
    int num_entries = 0;

    // Keep the program running until the user decides to quit
    while (1) {
        // Print the current phone book
        printf("Current phone book:\n");
        for (int i = 0; i < num_entries; i++) {
            printf("%d. %s %s\n", i + 1, phone_book[i].name, phone_book[i].number);
        }

        // Ask the user for input
        printf("Add a new entry? (y/n): ");
        char input = getchar();

        if (input == 'y' || input == 'Y') {
            // Ask the user for the name and number
            printf("Enter name: ");
            char name[50];
            fgets(name, 50, stdin);
            printf("Enter number: ");
            char number[20];
            fgets(number, 20, stdin);

            // Insert the new entry into the phone book
            insert_entry(phone_book, num_entries, name, number);
        } else if (input == 'd' || input == 'D') {
            // Ask the user to delete an entry
            printf("Enter the name of the entry to delete: ");
            char name[50];
            fgets(name, 50, stdin);

            // Delete the entry from the phone book
            delete_entry(phone_book, num_entries, name);
        } else {
            break;
        }
    }

    // Print the final phone book before exiting
    printf("Final phone book:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%d. %s %s\n", i + 1, phone_book[i].name, phone_book[i].number);
    }

    return 0;
}