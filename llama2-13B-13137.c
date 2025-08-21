//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1
#define FALSE 0

#define CODE_RED 1
#define CODE_GREEN 2
#define CODE_BLUE 3

#define PHONE_BOOK 1
#define PHONE_NUMBER 2

#define MAX_NAME_LENGTH 20
#define MAX_NUMBER_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];
} phone_entry;

phone_entry phone_book[10];
int current_entry = 0;

void add_entry(char *name, char *number) {
    if (current_entry == 10) {
        printf("Phone book is full! Please delete some entries first.\n");
        return;
    }
    strcpy(phone_book[current_entry].name, name);
    strcpy(phone_book[current_entry].number, number);
    current_entry++;
}

void delete_entry(int index) {
    if (index < 0 || index >= current_entry) {
        printf("Invalid entry index! Please try again.\n");
        return;
    }
    memset(&phone_book[index], 0, sizeof(phone_entry));
    current_entry--;
}

void search_entry(char *name) {
    int i;
    for (i = 0; i < current_entry; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            printf("Found entry: %s %s\n", phone_book[i].name, phone_book[i].number);
            return;
        }
    }
    printf("Entry not found.\n");
}

void main() {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];

    while (1) {
        printf("Phone book menu:\n");
        printf("1. Add entry\n");
        printf("2. Delete entry\n");
        printf("3. Search entry\n");
        printf("4. Exit\n");

        int choice = getchar();

        if (choice == '1') {
            printf("Enter name: ");
            fgets(name, MAX_NAME_LENGTH, stdin);
            printf("Enter number: ");
            fgets(number, MAX_NUMBER_LENGTH, stdin);
            add_entry(name, number);
        } else if (choice == '2') {
            int index = getchar() - '1';
            delete_entry(index);
        } else if (choice == '3') {
            char name_to_search[MAX_NAME_LENGTH];
            printf("Enter name to search: ");
            fgets(name_to_search, MAX_NAME_LENGTH, stdin);
            search_entry(name_to_search);
        } else if (choice == '4') {
            break;
        } else {
            printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}