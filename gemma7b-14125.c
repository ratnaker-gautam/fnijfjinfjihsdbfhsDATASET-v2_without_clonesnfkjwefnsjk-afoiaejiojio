//Gemma-7B DATASET v1.0 Category: Personal Finance Planner ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 255

typedef struct Person {
    char name[MAX_NAME_LENGTH];
    int age;
    double income;
    struct Person* next;
} Person;

int main() {
    Person* head = NULL;
    char command;

    printf("Welcome to the Personal Finance Planner!\n");

    while (1) {
        printf("Enter a command (add, list, quit): ");
        scanf("%c", &command);

        switch (command) {
            case 'a':
                addPerson(&head);
                break;
            case 'l':
                listPersons(head);
                break;
            case 'q':
                quit(head);
                break;
            default:
                printf("Invalid command.\n");
                break;
        }
    }

    return 0;
}

void addPerson(Person** head) {
    Person* newPerson = malloc(sizeof(Person));
    printf("Enter your name: ");
    scanf("%s", newPerson->name);
    printf("Enter your age: ");
    scanf("%d", &newPerson->age);
    printf("Enter your income: ");
    scanf("%lf", &newPerson->income);

    newPerson->next = *head;
    *head = newPerson;
}

void listPersons(Person* head) {
    while (head) {
        printf("Name: %s, Age: %d, Income: %.2lf\n", head->name, head->age, head->income);
        head = head->next;
    }
}

void quit(Person* head) {
    free(head);
    exit(0);
}