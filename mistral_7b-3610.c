//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIST_SIZE 100
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} list_item;

list_item list[MAX_LIST_SIZE];
int list_size = 0;

void add_to_list(const char *name, const char *email) {
    if (list_size >= MAX_LIST_SIZE) {
        printf("List is full. Cannot add %s %s.\n", name, email);
        return;
    }
    strcpy(list[list_size].name, name);
    strcpy(list[list_size].email, email);
    list_size++;
}

void remove_from_list(const char *name) {
    int i;
    for (i = 0; i < list_size; i++) {
        if (strcmp(list[i].name, name) == 0) {
            for (int j = i; j < list_size - 1; j++) {
                strcpy(list[j].name, list[j+1].name);
                strcpy(list[j].email, list[j+1].email);
            }
            list_size--;
            return;
        }
    }
    printf("Cannot find %s in the list.\n", name);
}

void print_list() {
    int i;
    printf("List contains:\n");
    for (i = 0; i < list_size; i++) {
        printf("%s: %s\n", list[i].name, list[i].email);
    }
}

int main() {
    add_to_list("John Doe", "john.doe@example.com");
    add_to_list("Jane Doe", "jane.doe@example.com");
    add_to_list("Bob Smith", "bob.smith@example.com");
    print_list();
    remove_from_list("Jane Doe");
    print_list();
    add_to_list("Alice Johnson", "alice.johnson@example.com");
    print_list();
    return 0;
}