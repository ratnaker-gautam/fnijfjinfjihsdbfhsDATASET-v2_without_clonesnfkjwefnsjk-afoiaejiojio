//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct contact {
    char name[25];
    char number[12];
};

typedef struct contact Contact;

int main() {
    int choice;
    Contact list[100];
    int numContacts = 0;

    while (1) {
        printf("My Dearest, what would you like to do?\n");
        printf("1. Add a new contact\n");
        printf("2. Find a contact by name\n");
        printf("3. Find a contact by number\n");
        printf("4. Print all contacts\n");
        printf("5. Exit\n");
        printf("> ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (numContacts == 100) {
                    printf("My darling, my phone book is full.\n");
                } else {
                    printf("Enter the name of your beloved: ");
                    scanf("%s", list[numContacts].name);
                    printf("Enter their precious number: ");
                    scanf("%s", list[numContacts].number);
                    numContacts++;
                    printf("Your contact has been added, my love.\n");
                }
                break;
            case 2:
                char name[25];
                printf("Enter the name of the one you seek: ");
                scanf("%s", name);
                int found = 0;
                for (int i = 0; i < numContacts; i++) {
                    if (strcmp(name, list[i].name) == 0) {
                        printf("Found your darling: %s\n", list[i].number);
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    printf("My deepest apologies, I cannot find your beloved.\n");
                }
                break;
            case 3:
                char number[12];
                printf("Enter the number of the one you desire: ");
                scanf("%s", number);
                found = 0;
                for (int i = 0; i < numContacts; i++) {
                    if (strcmp(number, list[i].number) == 0) {
                        printf("Found your heart's desire: %s\n", list[i].name);
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    printf("My sincerest regrets, I cannot find your love.\n");
                }
                break;
            case 4:
                if (numContacts == 0) {
                    printf("My darling, my phone book is empty.\n");
                } else {
                    printf("Here is a list of all my precious contacts:\n");
                    for (int i = 0; i < numContacts; i++) {
                        printf("%s: %s\n", list[i].name, list[i].number);
                    }
                }
                break;
            case 5:
                printf("Farewell, my beloved. May our love forever be in your heart.\n");
                exit(0);
            default:
                printf("My dearest, that is not a valid choice.\n");
        }
    }

    return 0;
}