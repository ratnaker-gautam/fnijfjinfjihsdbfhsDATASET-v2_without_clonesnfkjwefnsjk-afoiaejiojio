//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 100
#define MAX_EMAIL 200

typedef struct {
    char name[MAX_NAME];
    char email[MAX_EMAIL];
} Contact;

int compare_names(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int compare_emails(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void print_contact(Contact c) {
    printf("Name: %s\nEmail: %s\n", c.name, c.email);
}

int main() {
    Contact contacts[100];
    int num_contacts = 0;

    char input[1000];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char *name = strtok(input, ",");
        char *email = strtok(NULL, ",");

        if (name == NULL || email == NULL) {
            printf("Invalid input format.\n");
            continue;
        }

        strcpy(contacts[num_contacts].name, name);
        strcpy(contacts[num_contacts].email, email);
        num_contacts++;
    }

    qsort(contacts, num_contacts, sizeof(Contact), compare_names);

    for (int i = 0; i < num_contacts; i++) {
        print_contact(contacts[i]);
    }

    qsort(contacts, num_contacts, sizeof(Contact), compare_emails);

    for (int i = 0; i < num_contacts; i++) {
        print_contact(contacts[i]);
    }

    return 0;
}