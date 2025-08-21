//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a struct for a phone book entry
struct phone_entry {
    char name[50];
    char number[20];
};

// Define a function to print a list of phone book entries
void print_phone_book(struct phone_entry *phone_book) {
    int i;
    for (i = 0; i < 10; i++) {
        printf("%d: %s %s\n", i, phone_book[i].name, phone_book[i].number);
    }
}

// Define a function to add a new phone book entry
void add_entry(struct phone_entry *phone_book, char *name, char *number) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            printf("Sorry, there is already an entry with this name! 😔\n");
            return;
        }
    }
    printf("New entry added! 🎉\n");
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].number, number);
    i++;
}

int main() {
    struct phone_entry phone_book[10];
    char name[50];
    char number[20];

    // Initialize the phone book
    for (int i = 0; i < 10; i++) {
        printf("Enter name: ");
        fgets(name, 50, stdin);
        printf("Enter number: ");
        fgets(number, 20, stdin);
        add_entry(phone_book, name, number);
    }

    // Print the phone book
    print_phone_book(phone_book);

    return 0;
}