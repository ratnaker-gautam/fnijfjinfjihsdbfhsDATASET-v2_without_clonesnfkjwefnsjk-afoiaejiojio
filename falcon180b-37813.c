//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} contact;

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    contact recipients[100];
    int num_recipients;
} email;

int main() {
    contact contacts[100];
    int num_contacts = 0;
    int choice;

    do {
        printf("1. Add contact\n");
        printf("2. Remove contact\n");
        printf("3. List contacts\n");
        printf("4. Send email\n");
        printf("5. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter name: ");
                scanf("%s", contacts[num_contacts].name);
                printf("Enter email: ");
                scanf("%s", contacts[num_contacts].email);
                num_contacts++;
                break;
            case 2:
                printf("Enter name to remove: ");
                scanf("%s", contacts[num_contacts-1].name);
                num_contacts--;
                break;
            case 3:
                printf("List of contacts:\n");
                for (int i = 0; i < num_contacts; i++) {
                    printf("%s - %s\n", contacts[i].name, contacts[i].email);
                }
                break;
            case 4:
                email e;
                printf("Enter subject: ");
                scanf("%s", e.subject);
                printf("Enter message: ");
                scanf("%s", e.message);
                printf("Enter recipients (comma-separated): ");
                scanf("%s", e.recipients[0].email);
                e.num_recipients = 1;
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    } while (1);

    return 0;
}