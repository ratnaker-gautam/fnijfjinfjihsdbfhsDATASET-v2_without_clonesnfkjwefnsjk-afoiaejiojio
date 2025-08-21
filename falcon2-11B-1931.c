//Falcon2-11B DATASET v1.0 Category: Phone Book ; Style: portable
#include <stdio.h>

#define MAX_SIZE 100

typedef struct phone_book_entry {
    char name[50];
    int phone_number;
} PhoneBookEntry;

PhoneBookEntry phone_book[MAX_SIZE];
int phone_book_size = 0;

void add_phone_number(char name[], int phone_number) {
    if (phone_book_size == MAX_SIZE) {
        printf("Phone book is full.\n");
        return;
    }

    printf("Enter phone number: ");
    scanf("%d", &phone_book[phone_book_size].phone_number);
    printf("Enter name: ");
    scanf("%s", phone_book[phone_book_size].name);

    phone_book_size++;
}

void display_phone_book() {
    for (int i = 0; i < phone_book_size; i++) {
        printf("%s %d\n", phone_book[i].name, phone_book[i].phone_number);
    }
}

int main() {
    int choice;

    while (1) {
        printf("\nWhat would you like to do?\n");
        printf("1. Add a phone number\n");
        printf("2. Display phone book\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char name[50];
                int phone_number;

                printf("Enter name: ");
                scanf("%s", name);
                printf("Enter phone number: ");
                scanf("%d", &phone_number);
                add_phone_number(name, phone_number);
                break;
            case 2:
                display_phone_book();
                break;
            case 3:
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}