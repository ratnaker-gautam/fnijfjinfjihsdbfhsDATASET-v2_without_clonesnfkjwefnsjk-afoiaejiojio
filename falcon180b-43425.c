//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} contact;

void add_contact(contact *list, int *size, char *name, char *email) {
    strcpy(list[*size].name, name);
    strcpy(list[*size].email, email);
    (*size)++;
}

void print_contacts(contact *list, int size) {
    printf("Name\tEmail\n");
    for (int i = 0; i < size; i++) {
        printf("%s\t%s\n", list[i].name, list[i].email);
    }
}

void sort_contacts(contact *list, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (strcmp(list[i].name, list[j].name) > 0) {
                contact temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
        }
    }
}

int main() {
    contact list[100];
    int size = 0;

    add_contact(list, &size, "John Doe", "john.doe@example.com");
    add_contact(list, &size, "Jane Doe", "jane.doe@example.com");

    printf("Unsorted Contacts:\n");
    print_contacts(list, size);

    sort_contacts(list, size);

    printf("\nSorted Contacts:\n");
    print_contacts(list, size);

    return 0;
}