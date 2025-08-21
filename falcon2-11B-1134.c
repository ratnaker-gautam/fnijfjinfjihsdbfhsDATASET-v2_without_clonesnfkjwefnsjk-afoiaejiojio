//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct email {
    char email[50];
    struct email* next;
};

struct email* head = NULL;

void add_email(char* email) {
    struct email* new_email = (struct email*) malloc(sizeof(struct email));
    if (new_email == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }
    strcpy(new_email->email, email);
    new_email->next = head;
    head = new_email;
}

void remove_email(char* email) {
    struct email* current = head;
    struct email* prev = NULL;

    while (current!= NULL && strcmp(current->email, email)!= 0) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("Email not found.\n");
        return;
    }

    if (prev == NULL) {
        head = current->next;
    } else {
        prev->next = current->next;
    }

    free(current);
}

void display_emails() {
    struct email* current = head;
    while (current!= NULL) {
        printf("%s\n", current->email);
        current = current->next;
    }
}

int main() {
    char* email1 = "john@example.com";
    char* email2 = "jane@example.com";
    char* email3 = "doe@example.com";

    add_email(email1);
    add_email(email2);
    add_email(email3);

    display_emails();

    remove_email(email1);

    display_emails();

    return 0;
}