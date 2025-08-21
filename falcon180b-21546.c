//Falcon-180B DATASET v1.0 Category: Email Client ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

typedef struct {
    char name[50];
    char email[100];
    time_t last_contact;
} contact;

void add_contact(contact *list, int *size, char *name, char *email) {
    strcpy(list[*size].name, name);
    strcpy(list[*size].email, email);
    list[*size].last_contact = time(NULL);
    (*size)++;
}

void print_contact(contact c) {
    printf("Name: %s\n", c.name);
    printf("Email: %s\n", c.email);
    printf("Last Contact: %s\n", ctime(&c.last_contact));
}

int main() {
    int size = 0;
    contact list[100];

    add_contact(list, &size, "John Doe", "johndoe@example.com");
    add_contact(list, &size, "Jane Smith", "janesmith@example.com");

    int choice;
    while(1) {
        printf("1. Add contact\n");
        printf("2. Print contacts\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                char name[50];
                char email[100];
                printf("Enter name: ");
                scanf("%s", name);
                printf("Enter email: ");
                scanf("%s", email);
                add_contact(list, &size, name, email);
                break;
            case 2:
                for(int i=0; i<size; i++) {
                    print_contact(list[i]);
                }
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}