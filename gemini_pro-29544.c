//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <assert.h>
#include <errno.h>
#include <ctype.h>

#define MAX_NAME_LEN 256
#define MAX_EMAIL_LEN 256
#define MAX_LIST_SIZE 1024

typedef struct mailing_list {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
    struct mailing_list *next;
} mailing_list;

mailing_list *head = NULL;
mailing_list *tail = NULL;

void add_to_mailing_list(char *name, char *email) {
    mailing_list *new_node = malloc(sizeof(mailing_list));
    if (!new_node) {
        fprintf(stderr, "Error: malloc() failed\n");
        exit(EXIT_FAILURE);
    }
    strcpy(new_node->name, name);
    strcpy(new_node->email, email);
    new_node->next = NULL;

    if (!head) {
        head = tail = new_node;
    } else {
        tail->next = new_node;
        tail = new_node;
    }
}

void remove_from_mailing_list(char *name) {
    mailing_list *prev = NULL;
    mailing_list *curr = head;

    while (curr && strcmp(curr->name, name) != 0) {
        prev = curr;
        curr = curr->next;
    }

    if (!curr) {
        fprintf(stderr, "Error: Name not found in mailing list\n");
        return;
    }

    if (prev) {
        prev->next = curr->next;
    } else {
        head = curr->next;
    }

    if (curr == tail) {
        tail = prev;
    }

    free(curr);
}

void print_mailing_list() {
    mailing_list *curr = head;

    while (curr) {
        printf("%s <%s>\n", curr->name, curr->email);
        curr = curr->next;
    }
}

int main() {
    add_to_mailing_list("Alice", "alice@example.com");
    add_to_mailing_list("Bob", "bob@example.com");
    add_to_mailing_list("Carol", "carol@example.com");

    print_mailing_list();

    remove_from_mailing_list("Bob");

    print_mailing_list();

    return 0;
}