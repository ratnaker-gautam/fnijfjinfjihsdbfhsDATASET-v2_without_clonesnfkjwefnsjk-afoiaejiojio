//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
} contact_t;

typedef struct {
    int size;
    contact_t *contacts;
} contact_list_t;

void init_contact_list(contact_list_t *list) {
    list->size = 0;
    list->contacts = NULL;
}

void add_contact(contact_list_t *list, const char *name, const char *email, const char *phone) {
    contact_t *contact = malloc(sizeof(contact_t));
    strncpy(contact->name, name, MAX_NAME_LENGTH);
    strncpy(contact->email, email, MAX_EMAIL_LENGTH);
    strncpy(contact->phone, phone, MAX_PHONE_LENGTH);
    list->contacts = realloc(list->contacts, sizeof(contact_t) * (list->size + 1));
    list->contacts[list->size] = *contact;
    list->size++;
}

void print_contact_list(contact_list_t *list) {
    for (int i = 0; i < list->size; i++) {
        printf("Name: %s\n", list->contacts[i].name);
        printf("Email: %s\n", list->contacts[i].email);
        printf("Phone: %s\n\n", list->contacts[i].phone);
    }
}

int main() {
    contact_list_t list;
    init_contact_list(&list);

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        char *name = NULL;
        char *email = NULL;
        char *phone = NULL;
        char *token = strtok(line, ",");
        while (token!= NULL) {
            if (name == NULL && isalpha(token[0])) {
                name = token;
            } else if (email == NULL && isalpha(token[0])) {
                email = token;
            } else if (phone == NULL && isdigit(token[0])) {
                phone = token;
            }
            token = strtok(NULL, ",");
        }
        if (name!= NULL && email!= NULL && phone!= NULL) {
            add_contact(&list, name, email, phone);
        }
    }

    print_contact_list(&list);

    return 0;
}