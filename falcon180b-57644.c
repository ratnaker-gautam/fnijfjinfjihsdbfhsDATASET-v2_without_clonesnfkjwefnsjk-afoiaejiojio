//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: modular
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char name[50];
    char phone[15];
} contact;

void add_contact(contact *book, int size, int *count, char name[], char phone[]) {
    if (*count >= size) {
        printf("Phone book is full. ");
        return;
    }

    strcpy(book[*count].name, name);
    strcpy(book[*count].phone, phone);

    (*count)++;
}

void search_contact(contact *book, int size, int count, char name[]) {
    int i;

    for (i = 0; i < count; i++) {
        if (strcmp(book[i].name, name) == 0) {
            printf("Name: %s\nPhone: %s\n", book[i].name, book[i].phone);
        }
    }
}

void delete_contact(contact *book, int size, int *count, char name[]) {
    int i;

    for (i = 0; i < *count; i++) {
        if (strcmp(book[i].name, name) == 0) {
            strcpy(book[i].name, "");
            strcpy(book[i].phone, "");
            (*count)--;
            return;
        }
    }

    printf("Contact not found. ");
}

int main() {
    contact book[100];
    int count = 0;

    add_contact(book, 100, &count, "John Doe", "123-4567");
    add_contact(book, 100, &count, "Jane Smith", "987-6543");

    search_contact(book, 100, count, "John Doe");

    delete_contact(book, 100, &count, "John Doe");

    return 0;
}