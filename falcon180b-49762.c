//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAIL_LENGTH 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} contact;

void add_contact(contact* list, int size, char* name, char* email) {
    if(size == 0) {
        printf("List is full!\n");
        return;
    }
    strcpy(list[size].name, name);
    strcpy(list[size].email, email);
    printf("Contact added successfully!\n");
}

void delete_contact(contact* list, int size, char* email) {
    int i;
    for(i=0; i<size; i++) {
        if(strcmp(list[i].email, email) == 0) {
            printf("Contact deleted successfully!\n");
            return;
        }
    }
    printf("Contact not found!\n");
}

void display_contacts(contact* list, int size) {
    printf("Name\tEmail\n");
    printf("----\t-----\n");
    int i;
    for(i=0; i<size; i++) {
        printf("%s\t%s\n", list[i].name, list[i].email);
    }
}

void send_mail(contact* list, int size, char* subject, char* message) {
    int i;
    for(i=0; i<size; i++) {
        printf("Sending mail to %s...\n", list[i].email);
    }
}

int main() {
    contact list[10];
    int size = 0;

    add_contact(list, size, "John Doe", "johndoe@example.com");
    add_contact(list, size, "Jane Doe", "janedoe@example.com");

    display_contacts(list, size);

    delete_contact(list, size, "johndoe@example.com");

    display_contacts(list, size);

    send_mail(list, size, "Test Mail", "Hello World!");

    return 0;
}