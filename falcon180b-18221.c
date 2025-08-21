//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100

typedef struct {
    char name[30];
    char phone[15];
} contact;

void add_contact(contact *book, int num_contacts, char *name, char *phone) {
    if (num_contacts >= MAX_CONTACTS) {
        printf("Phone book is full.\n");
        return;
    }
    strcpy(book[num_contacts].name, name);
    strcpy(book[num_contacts].phone, phone);
    num_contacts++;
}

void display_contacts(contact *book, int num_contacts) {
    printf("Name\t\tPhone Number\n");
    for (int i = 0; i < num_contacts; i++) {
        printf("%s\t\t%s\n", book[i].name, book[i].phone);
    }
}

void search_contact(contact *book, int num_contacts, char *name) {
    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(book[i].name, name) == 0) {
            printf("Name: %s\nPhone Number: %s\n", book[i].name, book[i].phone);
            return;
        }
    }
    printf("Contact not found.\n");
}

int main() {
    contact book[MAX_CONTACTS];
    int num_contacts = 0;

    add_contact(book, num_contacts, "John Doe", "123-456-7890");
    add_contact(book, num_contacts, "Jane Smith", "987-654-3210");

    display_contacts(book, num_contacts);

    search_contact(book, num_contacts, "John Doe");
    search_contact(book, num_contacts, "Bob Johnson");

    return 0;
}