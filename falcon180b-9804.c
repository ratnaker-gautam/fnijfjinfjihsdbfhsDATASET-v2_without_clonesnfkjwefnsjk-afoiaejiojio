//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_NUMBERS_PER_NAME 3

typedef struct {
    char name[MAX_NAME_LENGTH];
    int numbers[MAX_NUMBERS_PER_NAME];
    int num_numbers;
} contact;

void add_contact(contact* phone_book, int size, char* name, int number) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            phone_book[i].numbers[phone_book[i].num_numbers] = number;
            phone_book[i].num_numbers++;
            return;
        }
    }
    strcpy(phone_book[size].name, name);
    phone_book[size].numbers[0] = number;
    phone_book[size].num_numbers = 1;
    size++;
}

void delete_contact(contact* phone_book, int size, char* name) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            memmove(&phone_book[i], &phone_book[i+1], (size - i - 1) * sizeof(contact));
            size--;
            return;
        }
    }
}

void search_contact(contact* phone_book, int size, char* name) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            printf("name: %s\n", phone_book[i].name);
            printf("numbers:\n");
            int j;
            for (j = 0; j < phone_book[i].num_numbers; j++) {
                printf("%d\n", phone_book[i].numbers[j]);
            }
            return;
        }
    }
    printf("contact not found.\n");
}

int main() {
    contact phone_book[100];
    int size = 0;

    add_contact(phone_book, size, "alice", 123456);
    add_contact(phone_book, size, "bob", 789012);
    add_contact(phone_book, size, "charlie", 345678);

    search_contact(phone_book, size, "alice");

    delete_contact(phone_book, size, "bob");

    search_contact(phone_book, size, "bob");

    return 0;
}