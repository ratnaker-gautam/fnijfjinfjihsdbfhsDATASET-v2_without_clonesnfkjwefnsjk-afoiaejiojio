//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phone[15];
} contact;

void add_contact(contact* book, int size, char* name, char* phone) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(book[i].name, name) == 0) {
            printf("Contact already exists.\n");
            return;
        }
    }
    strcpy(book[size].name, name);
    strcpy(book[size].phone, phone);
    size++;
}

void delete_contact(contact* book, int size, char* name) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(book[i].name, name) == 0) {
            memmove(&book[i], &book[i+1], (size-i-1)*sizeof(contact));
            size--;
            return;
        }
    }
    printf("Contact not found.\n");
}

void search_contact(contact* book, int size, char* name) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(book[i].name, name) == 0) {
            printf("Name: %s\nPhone: %s\n", book[i].name, book[i].phone);
            return;
        }
    }
    printf("Contact not found.\n");
}

int main() {
    contact book[MAX_CONTACTS];
    int size = 0;

    add_contact(book, size, "John Doe", "555-1234");
    add_contact(book, size, "Jane Smith", "555-5678");

    search_contact(book, size, "John Doe");
    delete_contact(book, size, "John Doe");

    return 0;
}