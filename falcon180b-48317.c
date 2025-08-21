//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

typedef struct {
    char *name;
    int age;
    char *email;
} Person;

void create_person(Person *p, char *name, int age, char *email) {
    p->name = strdup(name);
    p->age = age;
    p->email = strdup(email);
}

void print_person(Person *p) {
    printf("Name: %s\n", p->name);
    printf("Age: %d\n", p->age);
    printf("Email: %s\n", p->email);
}

void delete_person(Person *p) {
    free(p->name);
    free(p->email);
    free(p);
}

int main() {
    Person *person = NULL;

    int choice;
    do {
        printf("\n1. Create person\n2. Print person\n3. Delete person\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char name[50], email[100];
            int age;
            printf("Enter name: ");
            scanf("%s", name);
            printf("Enter age: ");
            scanf("%d", &age);
            printf("Enter email: ");
            scanf("%s", email);
            create_person(person, name, age, email);
            break;

        case 2:
            if (person!= NULL) {
                print_person(person);
            } else {
                printf("No person created yet.\n");
            }
            break;

        case 3:
            if (person!= NULL) {
                delete_person(person);
                person = NULL;
            } else {
                printf("No person created yet.\n");
            }
            break;

        case 4:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    } while (true);

    return 0;
}