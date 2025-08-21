//MISTRAL-7B DATASET v1.0 Category: Phone Book ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CONTACTS 100
#define TABLE_SIZE 127

typedef struct {
    char name[50];
    char phone[20];
} Contact;

int hash_func(const char *str) {
    int hash = 0;
    for (int i = 0; str[i]; i++) {
        hash += tolower((unsigned char)str[i]);
    }
    return hash % TABLE_SIZE;
}

struct Node {
    Contact contact;
    struct Node *next;
};

struct HashTable {
    struct Node *nodes[TABLE_SIZE];
};

void init_hash_table(struct HashTable *ht) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        ht->nodes[i] = NULL;
    }
}

void add_contact(struct HashTable *ht, const Contact *contact) {
    int index = hash_func(contact->name);
    struct Node *node = malloc(sizeof(struct Node));
    node->contact = *contact;
    node->next = ht->nodes[index];
    ht->nodes[index] = node;
}

Contact find_contact(const struct HashTable *ht, const char *name) {
    int index = hash_func(name);
    for (struct Node *node = ht->nodes[index]; node; node = node->next) {
        if (strcmp(node->contact.name, name) == 0) {
            return node->contact;
        }
    }
    (void)puts("Contact not found.");
    Contact empty;
    return empty;
}

void delete_contact(struct HashTable *ht, const char *name) {
    int index = hash_func(name);
    struct Node **prev = &ht->nodes[index];
    struct Node *current = ht->nodes[index];

    while (current && strcmp(current->contact.name, name) != 0) {
        prev = &current->next;
        current = current->next;
    }

    if (current) {
        *prev = current->next;
        free(current);
    }
}

int main() {
    struct HashTable phone_book;
    init_hash_table(&phone_book);

    int choice;
    do {
        puts("Phone Book Menu:");
        puts("1. Add Contact");
        puts("2. Search Contact");
        puts("3. Delete Contact");
        puts("4. Quit");
        scanf("%d", &choice);

        switch (choice) {
        case 1: {
            Contact new_contact;
            puts("Enter contact name:");
            scanf("%s", new_contact.name);
            puts("Enter contact phone number:");
            scanf("%s", new_contact.phone);
            add_contact(&phone_book, &new_contact);
            break;
        }
        case 2: {
            char name[50];
            puts("Enter contact name to search:");
            scanf("%s", name);
            Contact found_contact = find_contact(&phone_book, name);
            if (found_contact.name[0]) {
                printf("Name: %s\nPhone: %s\n", found_contact.name, found_contact.phone);
            }
            break;
        }
        case 3: {
            char name[50];
            puts("Enter contact name to delete:");
            scanf("%s", name);
            delete_contact(&phone_book, name);
            break;
        }
        case 4:
            break;
        default:
            puts("Invalid choice.");
        }
    } while (choice != 4);

    return 0;
}