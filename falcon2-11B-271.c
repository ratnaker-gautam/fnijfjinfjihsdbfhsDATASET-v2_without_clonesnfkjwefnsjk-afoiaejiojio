//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 20
#define MAX_EMAIL_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Contact;

int main() {
    Contact contacts[10];
    int i = 0, j = 0;

    // Populate the array
    printf("Enter the name of the first contact:\n");
    fgets(contacts[i].name, MAX_NAME_LENGTH, stdin);
    fgets(contacts[i].email, MAX_EMAIL_LENGTH, stdin);
    i++;
    printf("Enter the name of the second contact:\n");
    fgets(contacts[i].name, MAX_NAME_LENGTH, stdin);
    fgets(contacts[i].email, MAX_EMAIL_LENGTH, stdin);
    i++;
    printf("Enter the name of the third contact:\n");
    fgets(contacts[i].name, MAX_NAME_LENGTH, stdin);
    fgets(contacts[i].email, MAX_EMAIL_LENGTH, stdin);
    i++;
    printf("Enter the name of the fourth contact:\n");
    fgets(contacts[i].name, MAX_NAME_LENGTH, stdin);
    fgets(contacts[i].email, MAX_EMAIL_LENGTH, stdin);
    i++;
    printf("Enter the name of the fifth contact:\n");
    fgets(contacts[i].name, MAX_NAME_LENGTH, stdin);
    fgets(contacts[i].email, MAX_EMAIL_LENGTH, stdin);
    i++;
    printf("Enter the name of the sixth contact:\n");
    fgets(contacts[i].name, MAX_NAME_LENGTH, stdin);
    fgets(contacts[i].email, MAX_EMAIL_LENGTH, stdin);
    i++;
    printf("Enter the name of the seventh contact:\n");
    fgets(contacts[i].name, MAX_NAME_LENGTH, stdin);
    fgets(contacts[i].email, MAX_EMAIL_LENGTH, stdin);
    i++;
    printf("Enter the name of the eighth contact:\n");
    fgets(contacts[i].name, MAX_NAME_LENGTH, stdin);
    fgets(contacts[i].email, MAX_EMAIL_LENGTH, stdin);
    i++;
    printf("Enter the name of the ninth contact:\n");
    fgets(contacts[i].name, MAX_NAME_LENGTH, stdin);
    fgets(contacts[i].email, MAX_EMAIL_LENGTH, stdin);
    i++;
    printf("Enter the name of the tenth contact:\n");
    fgets(contacts[i].name, MAX_NAME_LENGTH, stdin);
    fgets(contacts[i].email, MAX_EMAIL_LENGTH, stdin);
    i++;

    printf("Mailing List Manager\n");
    printf("-------------------------\n");
    printf("Name\t\tEmail\n");
    printf("-------------------------\n");

    for (j = 0; j < i; j++) {
        printf("%s\t\t%s\n", contacts[j].name, contacts[j].email);
    }

    printf("-------------------------\n");

    return 0;
}