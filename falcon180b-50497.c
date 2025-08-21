//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 64
#define MAX_PHONE_NUMBER_LENGTH 16

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} contact;

void add_contact(contact* phone_book, int* contact_count, const char* name, const char* phone_number) {
    if (*contact_count >= 100) {
        printf("Phone book is full.\n");
        return;
    }

    strncpy(phone_book[*contact_count].name, name, MAX_NAME_LENGTH);
    strncpy(phone_book[*contact_count].phone_number, phone_number, MAX_PHONE_NUMBER_LENGTH);

    (*contact_count)++;
}

void search_contact(contact* phone_book, int contact_count, const char* name) {
    int i;

    for (i = 0; i < contact_count; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            printf("Found contact:\nName: %s\nPhone number: %s\n", phone_book[i].name, phone_book[i].phone_number);
            break;
        }
    }

    if (i == contact_count) {
        printf("Contact not found.\n");
    }
}

void delete_contact(contact* phone_book, int* contact_count, const char* name) {
    int i;

    for (i = 0; i < *contact_count; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            memmove(&phone_book[i], &phone_book[i+1], (*contact_count - i - 1) * sizeof(contact));
            (*contact_count)--;
            break;
        }
    }
}

int main() {
    contact phone_book[100];
    int contact_count = 0;

    add_contact(phone_book, &contact_count, "John Doe", "555-1234");
    add_contact(phone_book, &contact_count, "Jane Smith", "555-5678");

    search_contact(phone_book, contact_count, "John Doe");
    search_contact(phone_book, contact_count, "Jane Smith");

    delete_contact(phone_book, &contact_count, "John Doe");

    return 0;
}