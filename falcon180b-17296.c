//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAILS_PER_PERSON 10
#define MAX_EMAILS 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char emails[MAX_EMAILS_PER_PERSON][MAX_NAME_LENGTH];
    int numEmails;
} Person;

typedef struct {
    Person people[MAX_EMAILS];
    int numPeople;
} MailingList;

void addPerson(MailingList* list) {
    char name[MAX_NAME_LENGTH];
    printf("Enter a name: ");
    scanf("%s", name);

    Person* person = &list->people[list->numPeople];
    strcpy(person->name, name);
    person->numEmails = 0;

    list->numPeople++;
}

void addEmail(MailingList* list, int personIndex) {
    Person* person = &list->people[personIndex];

    if (person->numEmails >= MAX_EMAILS_PER_PERSON) {
        printf("This person already has %d emails. Cannot add more.\n", MAX_EMAILS_PER_PERSON);
        return;
    }

    char email[MAX_NAME_LENGTH];
    printf("Enter an email address: ");
    scanf("%s", email);

    strcpy(person->emails[person->numEmails], email);
    person->numEmails++;
}

void printList(MailingList* list) {
    for (int i = 0; i < list->numPeople; i++) {
        Person* person = &list->people[i];

        printf("Name: %s\n", person->name);

        for (int j = 0; j < person->numEmails; j++) {
            printf("Email %d: %s\n", j + 1, person->emails[j]);
        }

        printf("\n");
    }
}

int main() {
    MailingList list;
    list.numPeople = 0;

    while (1) {
        printf("\nMailing List Manager\n");
        printf("1. Add a person\n");
        printf("2. Add an email\n");
        printf("3. Print the list\n");
        printf("4. Exit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            addPerson(&list);
            break;

        case 2:
            int personIndex;
            printf("Enter the index of the person (starting from 0): ");
            scanf("%d", &personIndex);

            addEmail(&list, personIndex);
            break;

        case 3:
            printList(&list);
            break;

        case 4:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}