//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_NAME_LEN];
} contact;

int compare_names(const void *a, const void *b) {
    contact *c1 = (contact *)a;
    contact *c2 = (contact *)b;
    return strcmp(c1->name, c2->name);
}

int compare_emails(const void *a, const void *b) {
    contact *c1 = (contact *)a;
    contact *c2 = (contact *)b;
    return strcmp(c1->email, c2->email);
}

void print_contacts(contact *contacts, int count, int sort_by_name) {
    qsort(contacts, count, sizeof(contact), sort_by_name? compare_names : compare_emails);

    printf("Name\tEmail\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t%s\n", contacts[i].name, contacts[i].email);
    }
}

int main() {
    contact contacts[100];
    int count = 0;

    char input[MAX_NAME_LEN];
    while (fgets(input, MAX_NAME_LEN, stdin)) {
        if (count >= 100) {
            printf("Error: Maximum contacts reached.\n");
            break;
        }

        char *name = strtok(input, ",");
        char *email = strtok(NULL, ",");

        if (name == NULL || email == NULL) {
            printf("Error: Invalid input.\n");
            continue;
        }

        strcpy(contacts[count].name, name);
        strcpy(contacts[count].email, email);
        count++;
    }

    printf("Enter 1 to sort by name or 2 to sort by email: ");
    int sort_by_name_choice;
    scanf("%d", &sort_by_name_choice);

    print_contacts(contacts, count, sort_by_name_choice == 1);

    return 0;
}