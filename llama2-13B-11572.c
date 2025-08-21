//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define a structure to hold the phone book entries
struct phone_entry {
    char name[50];
    char number[20];
};

// Define a function to print the phone book entries
void print_phone_book(struct phone_entry *phone_book) {
    int i;
    for (i = 0; i < 10; i++) {
        printf("%d. %s %s\n", i + 1, phone_book[i].name, phone_book[i].number);
    }
}

// Define a function to add a new phone book entry
void add_entry(struct phone_entry *phone_book, char *name, char *number) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            printf("Phone book already contains an entry for %s\n", name);
            return;
        }
    }
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].number, number);
    i++;
}

// Define the phone book array
struct phone_entry phone_book[10];

int main() {
    int choice;

    // Print the phone book
    print_phone_book(phone_book);

    do {
        printf("Enter a choice (1-10): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char name[50];
                char number[20];
                printf("Enter a name: ");
                scanf("%s", name);
                printf("Enter a number: ");
                scanf("%s", number);
                add_entry(phone_book, name, number);
                break;
            case 2:
                // Print the phone book again
                print_phone_book(phone_book);
                break;
            default:
                printf("Invalid choice\n");
                break;
        }
    } while (choice != 2);

    return 0;
}