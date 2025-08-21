//GEMINI-pro DATASET v1.0 Category: Educational ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 32
#define MAX_EMAIL_LENGTH 64
#define MAX_PHONE_NUMBER_LENGTH 16

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} contact;

typedef struct {
    contact *contacts;
    int num_contacts;
} address_book;

address_book *create_address_book() {
    address_book *ab = malloc(sizeof(address_book));
    if (ab == NULL) {
        return NULL;
    }

    ab->contacts = malloc(sizeof(contact) * 10);
    if (ab->contacts == NULL) {
        free(ab);
        return NULL;
    }

    ab->num_contacts = 0;

    return ab;
}

void destroy_address_book(address_book *ab) {
    if (ab == NULL) {
        return;
    }

    if (ab->contacts != NULL) {
        free(ab->contacts);
    }

    free(ab);
}

int add_contact(address_book *ab, contact *c) {
    if (ab == NULL || c == NULL) {
        return -1;
    }

    if (ab->num_contacts >= 10) {
        return -2;
    }

    ab->contacts[ab->num_contacts] = *c;
    ab->num_contacts++;

    return 0;
}

contact *find_contact_by_name(address_book *ab, char *name) {
    if (ab == NULL || name == NULL) {
        return NULL;
    }

    for (int i = 0; i < ab->num_contacts; i++) {
        if (strcmp(ab->contacts[i].name, name) == 0) {
            return &ab->contacts[i];
        }
    }

    return NULL;
}

int remove_contact_by_name(address_book *ab, char *name) {
    if (ab == NULL || name == NULL) {
        return -1;
    }

    for (int i = 0; i < ab->num_contacts; i++) {
        if (strcmp(ab->contacts[i].name, name) == 0) {
            for (int j = i; j < ab->num_contacts - 1; j++) {
                ab->contacts[j] = ab->contacts[j + 1];
            }

            ab->num_contacts--;

            return 0;
        }
    }

    return -2;
}

void print_address_book(address_book *ab) {
    if (ab == NULL) {
        return;
    }

    for (int i = 0; i < ab->num_contacts; i++) {
        printf("%s, %s, %s\n", ab->contacts[i].name, ab->contacts[i].email, ab->contacts[i].phone_number);
    }
}

int main() {
    address_book *ab = create_address_book();

    contact c1 = {.name = "John Doe", .email = "johndoe@example.com", .phone_number = "123-456-7890"};
    contact c2 = {.name = "Jane Doe", .email = "janedoe@example.com", .phone_number = "123-456-7891"};
    contact c3 = {.name = "John Smith", .email = "johnsmith@example.com", .phone_number = "123-456-7892"};

    add_contact(ab, &c1);
    add_contact(ab, &c2);
    add_contact(ab, &c3);

    print_address_book(ab);

    contact *c = find_contact_by_name(ab, "John Smith");
    if (c != NULL) {
        printf("Found contact: %s, %s, %s\n", c->name, c->email, c->phone_number);
    }

    remove_contact_by_name(ab, "Jane Doe");

    print_address_book(ab);

    destroy_address_book(ab);

    return 0;
}