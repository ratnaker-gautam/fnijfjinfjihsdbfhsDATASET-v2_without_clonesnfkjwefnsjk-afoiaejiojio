//Falcon2-11B DATASET v1.0 Category: Phone Book ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char name[100];
    char number[15];
} PhoneBookEntry;

typedef struct {
    int count;
    PhoneBookEntry entries[100];
} PhoneBook;

int main() {
    PhoneBook book;
    book.count = 0;

    printf("Enter name: ");
    fgets(book.entries[book.count].name, sizeof(book.entries[book.count].name), stdin);
    printf("Enter number: ");
    fgets(book.entries[book.count].number, sizeof(book.entries[book.count].number), stdin);
    book.count++;

    while (1) {
        printf("\nOptions:\n1. Add entry\n2. Search entry\n3. Delete entry\n4. Display all entries\n5. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                printf("Enter name: ");
                fgets(book.entries[book.count].name, sizeof(book.entries[book.count].name), stdin);
                printf("Enter number: ");
                fgets(book.entries[book.count].number, sizeof(book.entries[book.count].number), stdin);
                book.count++;
                break;
            }
            case 2: {
                printf("Enter name: ");
                fgets(book.entries[book.count].name, sizeof(book.entries[book.count].name), stdin);
                int found = 0;
                for (int i = 0; i < book.count; i++) {
                    if (strcmp(book.entries[i].name, book.entries[book.count].name) == 0) {
                        found = 1;
                        printf("Number: %s\n", book.entries[i].number);
                        break;
                    }
                }
                if (!found)
                    printf("Entry not found.\n");
                break;
            }
            case 3: {
                printf("Enter name: ");
                fgets(book.entries[book.count].name, sizeof(book.entries[book.count].name), stdin);
                int found = 0;
                for (int i = 0; i < book.count; i++) {
                    if (strcmp(book.entries[i].name, book.entries[book.count].name) == 0) {
                        found = 1;
                        printf("Number: %s\n", book.entries[i].number);
                        break;
                    }
                }
                if (!found)
                    printf("Entry not found.\n");
                break;
            }
            case 4: {
                for (int i = 0; i < book.count; i++) {
                    printf("Name: %s\nNumber: %s\n", book.entries[i].name, book.entries[i].number);
                }
                break;
            }
            case 5: {
                printf("Exiting...\n");
                return 0;
            }
        }
    }
}